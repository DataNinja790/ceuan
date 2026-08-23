#include <string.h>
#include <stdio.h>
#include "ceuan_db.h"
#include "fixed_buffer.h"
#include "dynamic_buffer.h"
#include "dict.h"
#include "cmd_string.h"
#include "cmd_generic.h"
#include "res_utils.h"
#include "utils.h"

typedef void (*ceuan_cmd_handler)(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

static dict* cmd_dict = NULL;

/**
 * 
 */
static int key_equal(void* key1, void* key2)
{
    return fixed_buffer_equal(key1, key2);
}

/**
 * 
 */
static size_t key_hash(void* key)
{
    return fixed_buffer_hash(key);
}

/**
 * 
 */
static void key_free(void* key)
{
    fixed_buffer_free(key);
}

/**
 * 实现说明: 创建一个字典表，并设置指令名称和对应执行函数
 */
int ceuan_cmd_init(void)
{
    cmd_dict = dict_new(8, key_equal, key_hash, key_free, NULL);
    if (cmd_dict == NULL)
    {
        return 1;
    }
    dict_set(cmd_dict, fixed_buffer_new("get", strlen("get")), cmd_get);
    dict_set(cmd_dict, fixed_buffer_new("set", strlen("set")), cmd_set);
    dict_set(cmd_dict, fixed_buffer_new("del", strlen("del")), cmd_del);
    dict_set(cmd_dict, fixed_buffer_new("keys", strlen("keys")), cmd_keys);
    dict_set(cmd_dict, fixed_buffer_new("config", strlen("config")), cmd_config_get);
    dict_set(cmd_dict, fixed_buffer_new("info", strlen("info")), cmd_info);
    dict_set(cmd_dict, fixed_buffer_new("ping", strlen("ping")), cmd_ping);
    return 0;
}

/**
 * 实现说明: 先根据args[0]获取指令名称，再通过指令名称获取对应的执行函数并执行
 */
int ceuan_cmd_dispatch(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf)
{
    if (cmd_dict == NULL || args_count <= 0)
    {
        return 1;
    }
    fixed_buffer* cmd_name = (fixed_buffer*)((char*)args[0] + sizeof(dynamic_buffer) - sizeof(fixed_buffer));
    fixed_buffer_to_lower(cmd_name);
    ceuan_cmd_handler handler = dict_get(cmd_dict, cmd_name);
    if (handler == NULL)
    {
        res_write_error(send_buf, "未知的命令");
        return 1;
    }
    handler(db, args + 1, args_count - 1, send_buf);
    return 0;
}

/**
 * 实现说明: 直接调用dict的free函数free这个字典表
 */
int ceuan_cmd_free(void)
{
    if (cmd_dict == NULL)
    {
        return 1;
    }
    dict_free(cmd_dict);
    return 0;
}