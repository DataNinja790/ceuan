#ifndef CMD_GENERIC_H
#define CMD_GENERIC_H

#include "ceuan_db.h"
#include "dynamic_buffer.h"

/**
 * 处理根据键删除数据的命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_del(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 处理查询所有键的命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_keys(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 处理查询当前数据库配置的命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_config_get(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 处理查询当前数据库配置的命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_info(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 处理查询当前数据库配置的命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_ping(ceuan_db* db, dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

#endif