#include "dynamic_buffer.h"
#include "cmd_parse.h"
#include "utils.h"

/* 缓存解析RESP报文后的args数组，方便复用 */
typedef struct cmd_args_pool
{
    /* RESP解析后的命令数组args */
    dynamic_buffer** args;
    /* args的长度 */
    size_t args_len;
} cmd_args_pool;

/* 静态cmd_args_pool实例 */
static cmd_args_pool args_pool = { 0 };

/**
 * 实现说明: 初始化args_pool
 */
static int cmd_args_pool_expand(size_t count)
{
    dynamic_buffer** new_args = realloc(args_pool.args, sizeof(dynamic_buffer*) * count);
    if (new_args == NULL)
    {
        return 1;
    }
    for (size_t i = args_pool.args_len; i < count; i++)
    {
        new_args[i] = dynamic_buffer_new(NULL, 0);
        if (new_args[i] == NULL)
        {
            for (size_t j = args_pool.args_len; j < i; j++)
            {
                dynamic_buffer_free(new_args[j]);
            }
            free(new_args);
            return 1;
        }
    }
    args_pool.args = new_args;
    args_pool.args_len = count;
    return 0;
}

/**
 * 实现说明: 先计算实际的容量，再申请args的内存并依次初始化，再设置长度
 */
int cmd_parse_pool_init(size_t args_len)
{
    args_len = util_round_up_pow2(args_len);
    args_pool.args = malloc(sizeof(dynamic_buffer*) * args_len);
    if (args_pool.args == NULL)
    {
        return 1;
    }
    for (size_t i = 0; i < args_len; i++)
    {
        args_pool.args[i] = dynamic_buffer_new(NULL, 0);
        if (args_pool.args[i] == NULL)
        {
            for (size_t j = 0; j < i; j++)
            {
                dynamic_buffer_free(args_pool.args[j]);
            }
            free(args_pool.args);
            return 1;
        }
    }
    args_pool.args_len = args_len;
    return 0;
}

/**
 * 实现说明: 先解析出RESP命令数组，再返回这个数组，并设置args_count
 */
dynamic_buffer** cmd_parse_parse(const char* resp_packet, size_t resp_packet_len, size_t* args_count)
{
    if (resp_packet == NULL || args_count == NULL)
    {
        return NULL;
    }
    // 先计算这个RESP的报文的元素个数
    size_t count = 0;
    for (size_t i = 0; i < resp_packet_len; i++)
    {
        if (resp_packet[i] == '\n')
        {
            util_bin_buf_all_digit_atoi(resp_packet + 1, i + 1 - 3, &count);
            break;
        }
    }
    if (count > args_pool.args_len)
    {
        if (cmd_args_pool_expand(count))
        {
            return NULL;
        }
    }
    // 记录$符号的位置，然后遇到了\n就计算当前二进制的长度，并写入对应的位置
    // 再通过算出来的二进制的长度+2来跳到下一个$位置
    size_t dollar_index = 0;
    size_t index = 0;
    size_t len = 0;
    for (size_t i = 0; i < resp_packet_len; i++)
    {
        if (resp_packet[i] == '$')
        {
            dollar_index = i;
        }
        else if (dollar_index && resp_packet[i] == '\n')
        {
            util_bin_buf_all_digit_atoi(resp_packet + dollar_index + 1, i - dollar_index + 1 - 3, &len);
            dynamic_buffer* new_buf = dynamic_buffer_write(args_pool.args[index], resp_packet + i + 1, len);
            if (new_buf == NULL)
            {
                return NULL;
            }
            args_pool.args[index] = new_buf;
            index++;
            i += (len + 2);
        }
    }
    *args_count = count;
    return args_pool.args;
}

/**
 * 实现说明: 直接释放args_pool内部成员的内存
 */
int cmd_parse_pool_free(void)
{
    for (size_t i = 0; i < args_pool.args_len; i++)
    {
        free(args_pool.args[i]);
    }
    free(args_pool.args);
    return 0;
}