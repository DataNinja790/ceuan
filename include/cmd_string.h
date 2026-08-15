#ifndef CMD_STRING_H
#define CMD_STRING_H

#include <stddef.h>
#include "ceuan_db.h"
#include "dynamic_buffer.h"

/**
 * 处理查询字符串命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_get(ceuan_db* db, const dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

/**
 * 处理设置键值对命令的函数
 * db: 需要查询的数据库指针（为NULL直接返回，并写入失败报文）
 * args: 参数数组（必须只能有一个元素，如果数量不对或为NULL直接返回，并写入失败报文）
 * args_count: 参数数组的长度（必须是一，如果数量不对直接返回，并写入失败报文）
 * send_buf: 用于写入返回报文（为NULL直接返回，不操作）
 * 无返回值
 */
void cmd_set(ceuan_db* db, const dynamic_buffer** args, size_t args_count, dynamic_buffer** send_buf);

#endif