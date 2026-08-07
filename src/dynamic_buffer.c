#include <stdlib.h>
#include <string.h>
#include "dynamic_buffer.h"

/*
 * 实现说明: 正常情况下是寻找比data_len大的下一个2的幂，如果len小于16直接返回16，
 * 如果大于4096则直接返回len，避免过大的内存分配
 */
static size_t dynamic_buffer_calc_cap(size_t data_len) {
    size_t cap = data_len;
    if (cap < 16) {
        cap = 16;
    }
    else if (cap > 4096) {
        return cap;
    }
    else {
        cap--;
        cap |= cap >> 1;
        cap |= cap >> 2;
        cap |= cap >> 4;
        cap |= cap >> 8;
        cap |= cap >> 16;
#if __SIZEOF_SIZE_T__ == 8
        cap |= cap >> 32;
#endif
        cap++;
    }
    return cap;
}

/* 
 * 实现说明: 创建一块内存，并把data所指向的内存数据拷贝到新创建的内存中，
 * 返回指向新创建的内存的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_new(const void* data, size_t len) {
    if (data == NULL) {
        len = 0;
    }
    size_t cap = dynamic_buffer_calc_cap(len);
    dynamic_buffer* buf = (dynamic_buffer*)malloc(sizeof(dynamic_buffer) + cap);
    if (buf == NULL) {
        return NULL;
    }
    buf->len = len;
    buf->cap = cap;
    if (data != NULL) {
        memcpy(buf->data, data, len);
    }
    return buf;
}

/*
 * 实现说明: 释放存储数据的结构体，如果为NULL直接返回不处理
 */
void dynamic_buffer_free(dynamic_buffer* buf) {
    if (buf == NULL) {
        return;
    }
    free(buf);
}

/*
 * 实现说明: 如果当前buf内部还有存储空间则直接写入数据，
 * 如果没有则使用realloc扩大内存空间并写入数据，
 */
dynamic_buffer* dynamic_buffer_write(dynamic_buffer* buf, const void* data, size_t len) {
    if (data == NULL) {
        return buf;
    }
    if (buf == NULL) {
        return NULL;
    }
    if (buf->cap >= len) {
        buf->len = len;
        memcpy(buf->data, data, len);
    }
    else {
        size_t cap = dynamic_buffer_calc_cap(len);
        dynamic_buffer* new_buf = (dynamic_buffer*)realloc(buf, sizeof(dynamic_buffer) + cap);
        if (new_buf == NULL) {
            return NULL;
        }
        new_buf->len = len;
        new_buf->cap = cap;
        memcpy(new_buf->data, data, len);
        return new_buf;
    }
    return buf;
}