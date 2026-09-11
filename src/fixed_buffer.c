#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <ctype.h>
#include <stdio.h>
#include "fixed_buffer.h"

/**
 * 实现说明: 创建一个无扩容功能的存储数据的结构体，并初始化这个结构体
 */
fixed_buffer* fixed_buffer_new(const void* data, size_t len)
{
    if (data == NULL || len <= 0)
    {
        return NULL;
    }
    fixed_buffer* buf = (fixed_buffer*)malloc(sizeof(fixed_buffer) + len);
    if (buf == NULL)
    {
        return NULL;
    }
    buf->len = len;
    memcpy(buf->data, data, len);
    return buf;
}

/**
 * 实现说明: 计算fixed_buffer类型的hash值
 */
size_t fixed_buffer_hash(const fixed_buffer* buf)
{
    if (buf == NULL)
    {
        return 0;
    }
    size_t seed = 0xc70f6907;
    const uint8_t* data = (const uint8_t*)buf->data;
    size_t len = buf->len;
    size_t h = seed ^ len;
    const size_t block_size = sizeof(size_t);
    const uint8_t *blocks = data;
    for(size_t i = len / block_size; i > 0; i--)
    {
        size_t k;
        memcpy(&k, blocks, block_size);
        blocks += block_size;

        const size_t m = 0x5bd1e995U;
        k *= m;
        k ^= k >> 24;
        k *= m;

        h *= m;
        h ^= k;
    }
    size_t remain = len % block_size;
    if(remain > 0)
    {
        size_t tail = 0;
        memcpy(&tail, blocks, remain);
        h ^= tail;
        const size_t m = 0x5bd1e995U;
        h *= m;
    }
    h ^= h >> 13;
    const size_t m = 0x5bd1e995U;
    h *= m;
    h ^= h >> 15;
    return h;
}

/**
 * 实现说明: 调用fixed_buffer_hash计算hash值
 */
size_t fixed_buffer_hash_void(const fixed_buffer* buf)
{
    return fixed_buffer_hash(buf);
}

/**
 * 实现说明: 
 */
void fixed_buffer_to_lower(fixed_buffer* buf)
{
    if (buf == NULL)
    {
        return;
    }
    unsigned char* p = (unsigned char*)buf->data;
    for (size_t i = 0; i < buf->len; i++)
    {
        p[i] = (unsigned char)tolower(p[i]);
    }
}

/**
 * 实现说明: 先判断buf1和buf2是否为NULL，再判断长度是否相同，最后使用memcmp判断是data是否相同
 */
int fixed_buffer_equal(const fixed_buffer* buf1, const fixed_buffer* buf2)
{
    if (buf1 == NULL || buf2 == NULL || buf1->len != buf2->len)
    {
        return 0;
    }
    return !memcmp(buf1->data, buf2->data, buf1->len);
}

/**
 * 实现说明: 调用fixed_buffer_equal判断两个fixed_buffer的结构体是否相同
 */
int fixed_buffer_equal_void(const void* buf1, const void* buf2)
{
    return fixed_buffer_equal((const fixed_buffer*)buf1, (const fixed_buffer*)buf2);
}

/**
 * 实现说明: 释放一个无扩容功能的存储数据的结构体内存
 */
void fixed_buffer_free(fixed_buffer* buf)
{
    if (buf == NULL)
    {
        return;
    }
    free(buf);
}

/**
 * 实现说明: 调用fixed_buffer_free释放一个无扩容功能的存储数据的结构体内存
 */
void fixed_buffer_free_void(void* buf)
{
    fixed_buffer_free((fixed_buffer*)buf);
}