#ifndef RES_UTILS_H
#define RES_UTILS_H

#include <stdint.h>
#include "dynamic_buffer.h"
#include "fixed_buffer.h"

/**
 * 按照RESP协议写入简单字符串到send_buf中
 * send_buf: 需要写入的缓冲区（为NULL直接返回，不操作）
 * str: 需要写入缓冲区的字符串（为NULL直接返回，不操作）
 * 无返回值
 */
void res_write_simple_str(dynamic_buffer** send_buf, const char* str);

/**
 * 按照RESP协议写入错误信息到send_buf中
 * send_buf: 需要写入的缓冲区（为NULL直接返回，不操作）
 * str: 需要写入缓冲区的错误信息（为NULL直接返回，不操作）
 * 无返回值
 */
void res_write_error(dynamic_buffer** send_buf, const char* error_str);

/**
 * 按照RESP协议写入数字到send_buf中
 * send_buf: 需要写入的缓冲区（为NULL直接返回，不操作）
 * num: 需要写入缓冲区的数字
 * is_negative: 0表示num是正数，非0表示num是负数
 * 无返回值
 */
void res_write_integer(dynamic_buffer** send_buf, uint64_t num, int is_negative);

/**
 * 按照RESP协议写入二进制到send_buf中
 * send_buf: 需要写入的缓冲区（为NULL直接返回，不操作）
 * data: 需要写入缓冲区的二进制（为NULL则写入的是长度为-1，没有data的RESP报文）
 * len: data的长度（必须小于等于data的实际长度）
 * 无返回值
 */
void res_write_bulk_str(dynamic_buffer** send_buf, const void* data, size_t len);

/**
 * 按照RESP协议写入数组到send_buf中
 * send_buf: 需要写入的缓冲区（为NULL直接返回，不操作）
 * arr: 需要写入的数组（为NULL则写入的是长度为0，没有元素的RESP报文）
 * arr_count: arr的长度（必须小于等于arr的实际长度）
 * 无返回值
 */
void res_write_arr(dynamic_buffer** send_buf, fixed_buffer** arr, size_t arr_count);

/**
 * 判断当前的报文是否有一份完整的RESP报文，如果有返回对应报文的长度，没有返回0
 * buf: 需要查找的报文
 * 返回值: 找到的RESP报文的长度，如果没有返回0
 */
size_t resp_get_full_len(const dynamic_buffer* buf);

#endif