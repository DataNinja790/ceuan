#include <string.h>
#include <stdio.h>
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
    *send_buf = dynamic_buffer_append(*send_buf, "删除了", strlen("删除了"));
    *send_buf = dynamic_buffer_append_u64_str(*send_buf, (uint64_t)del_count);
    *send_buf = dynamic_buffer_append(*send_buf, "个键", strlen("个键"));
    char buf[50] = { 0 };
    memcpy(buf, (*send_buf)->data, (*send_buf)->len);
    dynamic_buffer_clear(*send_buf);
    res_write_simple_str(send_buf, buf);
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
}