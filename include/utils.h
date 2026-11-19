#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>
#include <stdint.h>
#include "dynamic_buffer.h"

/**
 * 计算大于等于num的第一个2的整数次幂数
 * num: 整数
 * 返回值: 大于等于num的第一个2的整数次幂数
 */
size_t util_round_up_pow2(size_t num);

/**
 * 打印指定指针的后面len位的2进制
 * buf: 需要打印的指针
 * len: 打印长度
 * 无返回值
 */
void util_hex_dump(const void *buf, size_t len);

/**
 * 获取当前的毫秒级时间戳，注意这个时间戳是单调时钟，就是开机到现在的时间戳
 * 无参数
 * 返回值: 当前的毫秒级时间戳
 */
uint64_t util_get_current_ms(void);

/**
 * 判断buf中指定长度的部分是否全部是ascill数字的，是返回非0，并转换为数字写入out_num，不是返回0
 * buf: 需要处理的字符串指针（如果为NULL直接返回）
 * len: 需要处理的长度
 * out_num: 传出参数，存放结果（如果为NULL直接返回）
 * 返回值: 是数字返回非0，不是数字返回0
 */
int util_bin_buf_all_digit_atoi(const char* buf, size_t len, uint64_t* out_num);

/**
 * glob通配匹配，目前支持 * ?
 * pattern: 模式字节
 * p_len: 模式长度
 * str: 待匹配二进制key
 * s_len: key长度
 * 返回值: 1匹配成功，0不匹配
 */
int util_glob_match(const char* pattern, size_t p_len, const char* str, size_t s_len);

int util_opt_is(const dynamic_buffer* b, const char* s);

#endif