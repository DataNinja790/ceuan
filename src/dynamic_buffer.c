#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "dynamic_buffer.h"
#include "utils.h"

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
        cap = util_round_up_pow2(cap);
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
 * 实现说明: 如果buf1或buf2是NULL是直接返回0，如果buf1和buf2的len不相等直接返回0，
 * 否则使用memcmp比较buf1和buf2的data是否相等
 */
int dynamic_buffer_equal(const dynamic_buffer* buf1, const dynamic_buffer* buf2) {
    if (buf1 == NULL || buf2 == NULL) {
        return 0;
    }
    if (buf1->len != buf2->len) {
        return 0;
    }
    return memcmp(buf1->data, buf2->data, buf1->len) == 0;
}

/*
 * 实现说明: 如果当前buf内部还有存储空间则直接覆盖数据，
 * 如果没有则使用realloc扩大内存空间并覆盖数据，
 */
dynamic_buffer* dynamic_buffer_write(dynamic_buffer* buf, const void* data, size_t len) {
    if (data == NULL) {
        return buf;
    }
    if (buf == NULL) {
        return NULL;
    }
    dynamic_buffer* res_buf = buf;
    if (buf->cap < len) {
        size_t cap = dynamic_buffer_calc_cap(len);
        res_buf = (dynamic_buffer*)realloc(buf, sizeof(dynamic_buffer) + cap);
        if (res_buf == NULL) {
            return NULL;
        }
        res_buf->cap = cap;
    }
    res_buf->len = len;
    memcpy(res_buf->data, data, len);
    return res_buf;
}

/*
 * 实现说明: 如果当前buf内部还有存储空间则直接追加数据，
 * 如果没有则使用realloc扩大内存空间并追加数据，
 */
dynamic_buffer* dynamic_buffer_append(dynamic_buffer* buf, const void* data, size_t len) {
    if (data == NULL) {
        return buf;
    }
    if (buf == NULL) {
        return NULL;
    }
    dynamic_buffer* res_buf = buf;
    size_t buf_len = buf->len;
    size_t new_len = buf->len + len;
    if (buf->cap < new_len) {
        size_t cap = dynamic_buffer_calc_cap(new_len);
        res_buf = realloc(buf, sizeof(dynamic_buffer) + cap);
        if (res_buf == NULL) {
            return NULL;
        }
        res_buf->cap = cap;
    }
    res_buf->len = new_len;
    memcpy(res_buf->data + buf_len, data, len);
    return res_buf;
}

/**
 * 实现说明: 先转换数字为字符串到字符数组中，再追加到buf中
 */
dynamic_buffer* dynamic_buffer_append_u64_str(dynamic_buffer *buf, uint64_t num)
{
    dynamic_buffer* res_buf = buf;
    char num_str[32];
    size_t index = 31;
    do
    {
        num_str[index] = (char)((num % 10) + '0');
        num /= 10;
        index--;
    } while (num);
    res_buf = dynamic_buffer_append(res_buf, num_str + index + 1, 31 - index);
    return res_buf;
}

/**
 * 实现说明: 先判断n是否大于buf的len，如果大于则直接返回1，先计算新的长度
 * ，然后调用memmove把数据向前移动
 */
int dynamic_buffer_consume(dynamic_buffer* buf, size_t n)
{
    if (buf == NULL || buf->len < n)
    {
        return 1;
    }
    buf->len -= n;
    memmove(buf->data, buf->data + n, buf->len);
    return 0;
}

/*
 * 实现说明: 清空存储数据的结构体中的数据（把len设置成0，后续数据直接覆盖），
 * 如果为NULL直接返回不处理
 */
void dynamic_buffer_clear(dynamic_buffer* buf) {
    if (buf == NULL) {
        return;
    }
    buf->len = 0;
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