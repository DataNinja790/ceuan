#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include "dynamic_buffer.h"
#include "utils.h"

/**
 * 实现说明: 通过位运算计算下一个大于等于num的2的整数次幂数
 */
size_t util_round_up_pow2(size_t num) 
{
    num--;
    num |= num >> 1;
    num |= num >> 2;
    num |= num >> 4;
    num |= num >> 8;
    num |= num >> 16;
#if __SIZEOF_SIZE_T__ == 8
    num |= num >> 32;
#endif
    num++;
    return num;
}

/**
 * 实现说明: 打印指定长度的2进制
 */
void util_hex_dump(const void *buf, size_t len)
{
    const unsigned char *p = (const unsigned char *)buf;
    size_t i;
    for(i = 0; i < len; i++)
    {
        if(i % 16 == 0)
        {
            if(i > 0)
            {
                //打印ascii列
                printf(" |");
                size_t j;
                for(j = i - 16; j < i; j++)
                {
                    unsigned char c = p[j];
                    if(c >= 32 && c <=126)
                        printf("%c", c);
                    else
                        printf(".");
                }
                printf("|\n");
            }
        }
        printf("%02x ", p[i]);
    }
    //剩余不足16字节的行补齐
    size_t remain = i % 16;
    if(remain > 0)
    {
        for(size_t k = remain; k < 16;k++) printf("   ");
        printf(" |");
        for(size_t j = i - remain; j < i; j++)
        {
            unsigned char c = p[j];
            if(c >=32 && c <=126) printf("%c",c);
            else printf(".");
        }
        printf("|\n");
    }
}

/**
 * 实现说明: 获取当前的毫秒级时间戳
 */
uint64_t util_get_current_ms(void)
{
    struct timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);
    return (uint64_t)tp.tv_sec * 1000U + (uint64_t)(tp.tv_nsec / 1000000U);
}

/**
 * 实现说明: 从头到尾依次转换为数字加到out_num中
 */
int util_bin_buf_all_digit_atoi(const char* buf, size_t len, uint64_t* out_num)
{
    if (buf == NULL || out_num == NULL)
    {
        return 0;
    }
    uint64_t num = 0;
    uint64_t pow_10 = 1;
    for (size_t i = 0; i < len; i++)
    {
        if (buf[i] < '0' || buf[i] > '9')
        {
            return 0;
        }
        pow_10 *= 10;
    }
    pow_10 /= 10;
    for (size_t i = 0; i < len; i++)
    {
        num += ((uint64_t)(buf[i] - '0') * pow_10);
        pow_10 /= 10;
    }
    *out_num = num;
    return 1;
}

/**
 * 实现说明: 
 */
int util_glob_match(const char* pattern, size_t p_len, const char* str, size_t s_len)
{
    size_t pi = 0;
    size_t si = 0;
    while (pi < p_len || si < s_len)
    {
        if (pi < p_len && pattern[pi] == '*')
        {
            pi++;
            if (pi == p_len)
            {
                return 1;
            }
            for (; si <= s_len; si++)
            {
                if (util_glob_match(pattern + pi, p_len - pi, str + si, s_len - si))
                {
                    return 1;
                }
            }
            return 0;
        }
        if (pi < p_len && pattern[pi] == '?')
        {
            pi++;
            si++;
            continue;
        }
        if (pi < p_len && si < s_len && pattern[pi] == str[si])
        {
            pi++;
            si++;
        }
        else
        {
            return 0;
        }
    }
    return (pi == p_len && si == s_len);
}

int util_opt_is(const dynamic_buffer* b, const char* s)
{
    const size_t n = strlen(s);
    if (b == NULL || b->len != n)
    {
        return 0;
    }
    for (size_t i = 0; i < n; i++)
    {
        if (tolower((unsigned char)b->data[i]) != (unsigned char)s[i])
        {
            return 0;
        }
    }
    return 1;
}