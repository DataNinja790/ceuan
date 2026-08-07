#include <stddef.h>

/* 存储数据的结构体 */
typedef struct {
    size_t len;     /* 数据长度 */
    size_t cap;     /* 容量 */
    char data[];    /* 数据 */
} dynamic_buffer;

/* 
 * 创建存储数据的结构体
 * data: 指向数据的指针，可以为NULL（创建空数据）
 * len: 数据长度
 * 返回值: 指向存储数据的结构体的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_new(const void* data, size_t len);

/* 
 * 释放存储数据的结构体 
 * buf: 指向需要释放的存储数据的结构体的指针，传入NULL安全无操作
 * 无返回值
 */
void dynamic_buffer_free(dynamic_buffer* buf);

/*
 * 写入数据到存储数据的结构体
 * buf: 指向存储数据的结构体的指针，传入NULL返回NULL
 * data: 指向数据的指针
 * len: 数据长度
 * 返回值: 指向存储数据的结构体的指针，如果原来的buf容量不足以存储新数据，
 * 则创建新的存储数据的结构体并返回指向它的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_write(dynamic_buffer* buf, const void* data, size_t len)