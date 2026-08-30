#ifndef CMD_PARSE_H
#define CMD_PARSE_H

#include <stdint.h>
#include "dynamic_buffer.h"
#include "utils.h"

/**
 * 初始化命令数组缓存
 * args_len: 命令数组缓存的初始长度
 * 返回值: 返回0表示初始化成功，返回1表示因为内存失败而初始化失败
 */
int cmd_parse_pool_init(size_t args_len);

/**
 * 解析RESP报文，并返回解析后的命令数组
 * packet: 需要解析的RESP报文（如果是NULL直接返回，不操作）
 * args_count: 传出参数，如果解析成功则表示命令数组的元素个数，解析失败是0（为NULL直接返回，不操作）
 * 返回值: 如果解析成功返回对应的命令数组指针，失败返回NULL
 */
dynamic_buffer** cmd_parse_parse(const char* resp_packet, size_t resp_packet_len, size_t* args_count);

/**
 * 释放命令数组缓存
 * 无参数
 * 返回值: 成功返回0，失败返回1
 */
int cmd_parse_pool_free(void);

#endif