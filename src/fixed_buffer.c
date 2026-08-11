#include <stdlib.h>
#include <string.h>
#include "fixed_buffer.h"

/**
 * 实现说明: 创建一个无扩容功能的存储数据的结构体，并初始化这个结构体
 */
fixed_buffer* fixed_buffer_new(void* data, size_t len)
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