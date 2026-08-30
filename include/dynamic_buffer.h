#ifndef DYNAMIC_BUFFER_H
#define DYNAMIC_BUFFER_H

#include <stdint.h>
#include <stddef.h>

/* 有扩容功能的存储数据的结构体 */
typedef struct dynamic_buffer {
    size_t cap;     /* 容量 */
    size_t len;     /* 数据长度 */
    char data[];    /* 数据 */
} dynamic_buffer;

/* 
 * 创建存储数据的结构体
 * data: 指向数据的指针（传入NULL时创建一个数据为空的内存空间）
 * len: 数据长度，注意必须小于等于data的实际大小（如果data为NULL直接不读取为0）
 * 返回值: 指向存储数据的结构体的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_new(const void* data, size_t len);

/*
 * 比较两个存储数据的结构体是否相等
 * buf1: 指向第一个存储数据的结构体的指针（传入NULL直接返回0不操作）
 * buf2: 指向第二个存储数据的结构体的指针（传入NULL直接返回0不操作）
 * 返回值: 如果两个存储数据的结构体相等则返回1，否则返回0
 */
int dynamic_buffer_equal(const dynamic_buffer* buf1, const dynamic_buffer* buf2);

/*
 * 写入数据到存储数据的结构体
 * buf: 指向存储数据的结构体的指针（传入NULL时直接返回NULL不操作）
 * data: 指向数据的指针（传入NULL直接返回buf不操作）
 * len: 数据长度，注意必须小于等于data的实际大小
 * 返回值: 指向存储数据的结构体的指针，如果原来的buf容量不足以存储新数据，
 * 则创建新的存储数据的结构体并返回指向它的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_write(dynamic_buffer* buf, const void* data, size_t len);

/*
 * 追加数据到存储数据的结构体
 * buf: 指向存储数据的结构体的指针（传入NULL时直接返回NULL不操作）
 * data: 指向数据的指针（传入NULL直接返回buf不操作）
 * len: 数据长度，注意必须小于等于data的实际大小
 * 返回值: 指向存储数据的结构体的指针，如果原来的buf容量不足以存储新数据，
 * 则创建新的存储数据的结构体并返回指向它的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_append(dynamic_buffer* buf, const void* data, size_t len);

/**
 * 将无符号64位整形数字转换为字符串再追加到dynamic_buffer中
 * buf: 需要追加的dynamic_buffer
 * num: 需要写入无符号64位整形数字
 * 返回值: 指向存储数据的结构体的指针，如果原来的buf容量不足以存储新数据，
 * 则创建新的存储数据的结构体并返回指向它的指针，如果创建失败则返回NULL
 */
dynamic_buffer* dynamic_buffer_append_u64_str(dynamic_buffer *buf, uint64_t num);

/**
 * 清空buf前n个字节的数据，后面的数据向前移动
 * buf: 需要操作的缓冲区（如果为NULL直接返回1）
 * n: 需要清空的长度（如果大于buf的实际大小，则直接返回1，不操作）
 * 返回值: 返回0表示成功，1表示参数有问题
 */
int dynamic_buffer_consume(dynamic_buffer* buf, size_t n);

/*
 * 清空存储数据的结构体中的数据
 * buf: 指向存储数据的结构体的指针（传入NULL时直接返回无操作）
 * 无返回值
 */
void dynamic_buffer_clear(dynamic_buffer* buf);

/* 
 * 释放存储数据的结构体 
 * buf: 指向需要释放的存储数据的结构体的指针（传入NULL是直接返回无操作）
 * 无返回值
 */
void dynamic_buffer_free(dynamic_buffer* buf);

#endif