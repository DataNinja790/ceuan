#include <string.h>
#include <stdio.h>
#include "cmd_generic.h"
#include "ceuan_db.h"
#include "dynamic_buffer.h"
#include "res_utils.h"
#include "fixed_buffer.h"
#include "utils.h"

/**
 * 实现说明: 先判断参数是否合法，不合法直接返回，合法则依次根据键删除
 */
void cmd_del(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    if (db == NULL)
    {
        res_write_error(send_buf, "数据库损坏，请重启");
        return;
    }
    if (args == NULL || args_count < 1)
    {
        res_write_error(send_buf, "参数数量不对，至少需要1个");
        return;
    }
    size_t del_count = 0;
    fixed_buffer* key = NULL;
    for (size_t i = 0; i < args_count; i++)
    {
        if (args[i] == NULL)
        {
            continue;
        }
        key = (fixed_buffer*)((char*)args[i] + sizeof(dynamic_buffer) - sizeof(fixed_buffer));
        if (!ceuan_db_delete(db, key))
        {
            del_count++;
        }
    }
    res_write_integer(send_buf, (uint64_t)del_count, 0);
}

/**
 * 实现说明: 先判断参数是否合法，不合法直接返回，合法则先获取所有的key，再根据util_glob_match函数选择出匹配的
 * key
 */
void cmd_keys(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    if (db == NULL)
    {
        res_write_error(send_buf, "数据库损坏，请重启");
        return;
    }
    if (args == NULL || args_count != 1 || args[0] == NULL)
    {
        res_write_error(send_buf, "参数数量不对，必须需要1个参数");
        return;
    }
    size_t key_count = 0;
    fixed_buffer** keys = ceuan_db_get_all_keys(db, &key_count);
    size_t index = 0;
    for (size_t i = 0; i < key_count; i++)
    {
        if (util_glob_match(args[0]->data, args[0]->len, keys[i]->data, keys[i]->len))
        {
            keys[index] = keys[i];
            index++;
        }
    }
    res_write_arr(send_buf, keys, index);
    free(keys);
}

/**
 * 实现说明: 主要是为了让redis-benchmark测试时正常，所以直接返回一个硬编码数组的RESP报文
 */
void cmd_config_get(
    __attribute__((unused)) ceuan_db* db, 
    __attribute__((unused)) dynamic_buffer** args, 
    __attribute__((unused)) size_t args_count, 
    dynamic_buffer** send_buf
)
{
    fixed_buffer** arr = calloc(4, sizeof(fixed_buffer*));
    arr[0] = fixed_buffer_new("hz", strlen("hz"));
    arr[1] = fixed_buffer_new("100", strlen("100"));
    arr[2] = fixed_buffer_new("maxmemory", strlen("maxmemory"));
    arr[3] = fixed_buffer_new("0", strlen("0"));
    res_write_arr(send_buf, arr, 4);
    for (int i = 0; i < 4; i++)
    {
        fixed_buffer_free(arr[i]);
    }
    free(arr);
}

/**
 * 实现说明: 主要是为了让redis-benchmark测试时正常，所以直接返回一个特殊的长文本的RESP报文
 */
void cmd_info(
    __attribute__((unused)) ceuan_db* db, 
    __attribute__((unused)) dynamic_buffer** args, 
    __attribute__((unused)) size_t args_count, 
    dynamic_buffer** send_buf
)
{
    char buf[] = "# Server\r\nredis_version:ceuan-1.0\r\ntcp_port:7000\r\nhz:100\r\n";
    res_write_bulk_str(send_buf, buf, strlen(buf));
}

/**
 * 实现说明: 直接往send_buf里面写hello
 */
void cmd_ping(
    __attribute__((unused)) ceuan_db* db, 
    __attribute__((unused)) dynamic_buffer** args, 
    __attribute__((unused)) size_t args_count, 
    dynamic_buffer** send_buf
)
{
    res_write_simple_str(send_buf, "hello");
}