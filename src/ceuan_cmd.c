#include <string.h>
#include <stdio.h>
#include "ceuan_cmd.h"
#include "ceuan_db.h"
#include "fixed_buffer.h"
#include "dynamic_buffer.h"
#include "dict.h"
#include "cmd_string.h"
#include "cmd_generic.h"
#include "res_utils.h"
#include "utils.h"

typedef void (*ceuan_cmd_handler)(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

typedef struct ceuan_command
{
    ceuan_cmd_handler handler;
} ceuan_command;

static dict* cmd_dict = NULL;

/**
 * 实现说明: 创建ceuan_command结构体并初始化
 */
static ceuan_command* ceuan_command_new(ceuan_cmd_handler handler)
{
    ceuan_command* command = malloc(sizeof(ceuan_command));
    if (command == NULL)
    {
        return NULL;
    }
    command->handler = handler;
    return command;
}

/**
 * 实现说明: 直接释放传过来的指针
 */
static int ceuan_command_free(ceuan_command* command)
{
    if (command == NULL)
    {
        return 1;
    }
    free(command);
    return 0;
}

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
 * 
 */
static void value_free(void* val)
{
    ceuan_command_free(val);
}

/**
 * 实现说明: 创建一个字典表，并设置指令名称和对应执行函数
 */
int ceuan_cmd_init(void)
{
    cmd_dict = dict_new(8, key_equal, key_hash, key_free, value_free);
    if (cmd_dict == NULL)
    {
        return 1;
    }
    dict_set(cmd_dict, fixed_buffer_new("get", strlen("get")), ceuan_command_new(cmd_get));
    dict_set(cmd_dict, fixed_buffer_new("set", strlen("set")), ceuan_command_new(cmd_set));
    dict_set(cmd_dict, fixed_buffer_new("del", strlen("del")), ceuan_command_new(cmd_del));
    dict_set(cmd_dict, fixed_buffer_new("keys", strlen("keys")), ceuan_command_new(cmd_keys));
    dict_set(cmd_dict, fixed_buffer_new("config", strlen("config")), ceuan_command_new(cmd_config_get));
    dict_set(cmd_dict, fixed_buffer_new("info", strlen("info")), ceuan_command_new(cmd_info));
    dict_set(cmd_dict, fixed_buffer_new("ping", strlen("ping")), ceuan_command_new(cmd_ping));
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
    ceuan_command* command = dict_get(cmd_dict, cmd_name);
    if (command == NULL || command->handler == NULL)
    {
        res_write_error(send_buf, "未知的命令");
        return 1;
    }
    command->handler(db, args + 1, args_count - 1, send_buf);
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