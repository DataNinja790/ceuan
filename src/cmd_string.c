#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "cmd_string.h"
#include "ceuan_db.h"
#include "dynamic_buffer.h"
#include "res_utils.h"
#include "utils.h"

/**
 * 实现说明: 先判断参数是否合法，不合法直接返回，并设置错误信息，合法则再判断键是否存在和对应的值类型是否匹配，
 * 不存在或不匹配直接返回并设置错误信息，所以通过则设置对应的值并返回
 */
void cmd_get(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf)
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
    if (args == NULL || args[0] == NULL || args_count != 1)
    {
        res_write_error(send_buf, "参数数量不对，应该是只有1个");
        return;
    }
    if (args[0]->len == 0)
    {
        res_write_error(send_buf, "键不能为空");
        return;
    }
    fixed_buffer* key = (fixed_buffer*)((char*)args[0] + sizeof(dynamic_buffer) - sizeof(fixed_buffer));
    value_obj* value = ceuan_db_get(db, key);
    if (value == NULL)
    {
        res_write_bulk_str(send_buf, NULL, 0);
        return;
    }
    if (value->type != OBJ_DYNAMIC_BUFFER)
    {
        res_write_bulk_str(send_buf, NULL, 0);
        return;
    }
    dynamic_buffer* value_buf = (dynamic_buffer*)value->value;
    res_write_bulk_str(send_buf, value_buf->data, value_buf->len);
}

/**
 * 实现说明: 先简单判断参数是否合法，然后依次匹配关键词，如果有重复或未知的直接返回并设置错误信息，全部通过则调用
 * 插入数据到数据库中的函数插入数据
 */
void cmd_set(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf)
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
    if (args_count > 5 || args_count < 2)
    {
        res_write_error(send_buf, "参数数量不对");
        return;
    }
    for (size_t i = 0; i < args_count; i++)
    {
        if (args[i] == NULL)
        {
            res_write_error(send_buf, "参数不对，存在空值");
            return;
        }
    }
    if (args[0]->len == 0)
    {
        res_write_error(send_buf, "键不能为空");
        return;
    }
    int nx = 0;
    int xx = 0;
    uint64_t expire_ms = 0;
    for (size_t i = 2; i < args_count; i++)
    {
        if (util_opt_is(args[i], "nx") || util_opt_is(args[i], "xx"))
        {
            if (nx || xx)
            {
                res_write_error(send_buf, "参数不对，未知的命令");
                return;
            }
            if (util_opt_is(args[i], "nx"))
            {
                nx = 1;
            }
            else
            {
                xx = 1;
            }
        }
        else if (util_opt_is(args[i], "ex") || util_opt_is(args[i], "px"))
        {
            if (expire_ms || i + 1 >= args_count)
            {
                res_write_error(send_buf, "参数不对，未知的命令");
                return;
            }
            int is_digit = util_bin_buf_all_digit_atoi(args[i + 1]->data, args[i + 1]->len, &expire_ms);
            if (!is_digit)
            {
                res_write_error(send_buf, "参数不对，未知的命令");
                return;
            }
            if (util_opt_is(args[i], "ex"))
            {
                expire_ms *= 1000;
            }
            i++;
        }
        else
        {
            res_write_error(send_buf, "参数不对，未知的命令");
            return;
        }
    }
    fixed_buffer* key = fixed_buffer_new(args[0]->data, args[0]->len);
    value_obj* value = value_obj_new(dynamic_buffer_new(args[1]->data, args[1]->len), OBJ_DYNAMIC_BUFFER);
    if (!ceuan_db_set_ex(db, key, value, nx, xx, expire_ms))
    {
        fixed_buffer_free(key);
        value_obj_free(value);
        res_write_bulk_str(send_buf, NULL, 0);
        return;
    }
    res_write_simple_str(send_buf, "OK");
}