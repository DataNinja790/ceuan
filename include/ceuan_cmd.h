#ifndef CEUAN_CMD_H
#define CEUAN_CMD_H

#include "ceuan_db.h"
#include "fixed_buffer.h"
#include "dynamic_buffer.h"
#include "dict.h"

/**
 * 创建一个存储指令名称和对应执行函数的字典表
 * 无参数
 * 返回值: 存储了指令名称和对应执行函数的字典表
 */
int ceuan_cmd_init(void);

/**
 * 根据args[0]的指令名称找到对应的执行函数，并执行
 * cmd_dict: 存储了指令名称和对应执行函数的字典表（如果为NULL直接返回）
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 返回值: 执行成功返回0，失败返回1
 */
int ceuan_cmd_dispatch(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 释放存储了指令名称和对应执行函数的字典表的内存
 * cmd_dict: 需要释放的存储了指令名称和对应执行函数的字典表的内存（如果为NULL直接返回）
 */
int ceuan_cmd_free(void);

#endif