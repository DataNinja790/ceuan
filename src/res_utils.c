#include <string.h>
#include <stdint.h>
#include "res_utils.h"
#include "dynamic_buffer.h"
#include "utils.h"
#include "fixed_buffer.h"

/**
 * 实现说明: 依次往send_buf填充"+"，str，"\r\n"
 */
void res_write_simple_str(dynamic_buffer** send_buf, const char* str)
{
    if (send_buf == NULL || *send_buf == NULL || str == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "+", strlen("+"));
    *send_buf = dynamic_buffer_append(*send_buf, str, strlen(str));
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/**
 * 实现说明: 依次往send_buf填充"-"，error_str，"\r\n"
 */
void res_write_error(dynamic_buffer** send_buf, const char* error_str)
{
    if (send_buf == NULL || *send_buf == NULL || error_str == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "-", strlen("-"));
    *send_buf = dynamic_buffer_append(*send_buf, error_str, strlen(error_str));
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/**
 * 实现说明: 依次往send_buf填充":"，num，"\r\n"
 */
void res_write_integer(dynamic_buffer** send_buf, uint64_t num, int is_negative)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, ":", strlen(":"));
    if (is_negative)
    {
        *send_buf = dynamic_buffer_append(*send_buf, "-", strlen("-"));
    }
    *send_buf = dynamic_buffer_append_u64_str(*send_buf, num);
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/** 
 * 实现说明: 如果data是NULL则依次往send_buf填充"$"，"-1"，"\r\n"，否则依次往send_buf填充"$"，len，"\r\n"，data，"\r\n"
 */
void res_write_bulk_str(dynamic_buffer** send_buf, const void* data, size_t len)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "$", strlen("$"));
    if (data == NULL)
    {
        *send_buf = dynamic_buffer_append(*send_buf, "-1", strlen("-1"));
    }
    else
    {
        *send_buf = dynamic_buffer_append_u64_str(*send_buf, (uint64_t)len);
        *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
        *send_buf = dynamic_buffer_append(*send_buf, data, len);
    }
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/**
 * 实现说明: 先依次插入"*", "元素个数", "\r\n"，再依次调用res_write_bulk_str插入数据
 */
void res_write_arr(dynamic_buffer** send_buf, fixed_buffer** arr, size_t arr_count)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    if (arr == NULL)
    {
        arr_count = 0;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "*", strlen("*"));
    *send_buf = dynamic_buffer_append_u64_str(*send_buf, (uint64_t)arr_count);
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
    for (size_t i = 0; i < arr_count; i++)
    {
        if (arr[i] == NULL)
        {
            continue;
        }
        res_write_bulk_str(send_buf, arr[i]->data, arr[i]->len);
    }
}

/**
 * 实现说明: 先计算参数个数，如果没有计算出来说明报文不完整，直接返回0，然后再根据$和\r计算每一个
 * 参数的长度，以此类推计算这个报文所以参数和数字所占长度，最后再加上args_count * 5 + 3就是一个
 * 完整RESP报文的长度，如果$和\r配对数量不足或buf的长度小于计算出来的完整报文长度则说明没有完整
 * 报文返回0，否则返回完整RESP报文的长度
 */
size_t resp_get_full_len(const dynamic_buffer* buf)
{
    if (buf == NULL || buf->data[0] != '*')
    {
        return 0;
    }
    size_t args_count = 0;
    size_t len = 0;
    size_t dollar_index = 0;
    size_t dollar_count = 0;
    for (size_t i = 0; i < buf->len; i++)
    {
        if (buf->data[i] == '\r')
        {
            util_bin_buf_all_digit_atoi(buf->data + 1, i - 1, &args_count);
            len += (i - 1);
            dollar_index = i + 2;
            break;
        }
    }
    if (args_count == 0)
    {
        return 0;
    }
    size_t data_len = 0;
    for (size_t i = dollar_index + 1; i < buf->len; i++)
    {
        if (buf->data[i] == '\r')
        {
            if (dollar_count == args_count)
            {
                break;
            }
            util_bin_buf_all_digit_atoi(buf->data + dollar_index + 1, i - dollar_index - 1, &data_len);
            len += (data_len + i - dollar_index - 1);
            i += (data_len + 5);
            dollar_index = i - 1;
            dollar_count++;
        }
    }
    len += (args_count * 5 + 3);
    if (dollar_count != args_count || buf->len < len)
    {
        return 0;
    }
    return len;
}