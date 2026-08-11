#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>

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
void hex_dump(const void *buf, size_t len);

#endif