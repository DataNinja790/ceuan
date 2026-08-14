#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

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
uint64_t util_get_current_ms();

#endif