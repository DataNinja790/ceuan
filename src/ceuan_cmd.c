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

/* 命令处理函数类型定义 ceuan_cmd_handler */
typedef void (*ceuan_cmd_handler)(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/* 命令结构体定义 */
typedef struct ceuan_command
{
    /* 命令处理函数指针 */
    ceuan_cmd_handler handler;
} ceuan_command;

/* 命令字典全局变量 */
static dict* cmd_dict = NULL;

/**
 * 创建一个 ceuan_command 对象并设置处理函数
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
 * 释放 ceuan_command 对象占用的内存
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
 * 调用 fixed_buffer 的 equal 比较函数
 */
static int key_equal(void* key1, void* key2)
{
    return fixed_buffer_equal(key1, key2);
}

/**
 * 调用 fixed_buffer 的 hash 函数
 */
static size_t key_hash(void* key)
{
    return fixed_buffer_hash(key);
}

/**
 * 调用 fixed_buffer 的 free 函数
 */
static void key_free(void* key)
{
    fixed_buffer_free(key);
}

/**
 * 释放 ceuan_command 对象
 */
static void value_free(void* val)
{
    ceuan_command_free(val);
}

/**
 * 初始化命令字典并注册内置命令处理函数
 */
int ceuan_cmd_init(void)
{
    cmd_dict = dict_new(8, DICT_ENTRY_VALUE_TYPE_PTR, key_equal, key_hash, key_free, value_free);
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
 * 从 args[0] 获取命令名称，查找对应命令处理函数并执行；未找到则返回错误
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
 * 释放 dict 并清理命令字典全局变量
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