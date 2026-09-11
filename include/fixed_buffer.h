#ifndef FIXED_BUFFER_H
#define FIXED_BUFFER_H

#include <stddef.h>

/* 无扩容功能的存储数据的结构体 */
typedef struct fixed_buffer 
{
    size_t len;     /* 数据长度 */
    char data[];    /* 数据 */
} fixed_buffer;

/**
 * 创建一个无扩容功能的存储数据的结构体
 * data: 需要存储的数据的指针（如果为NULL直接返回NULL，不操作）
 * len: 数据的长度（必须小于等于data的实际长度）
 * 返回值: 成功返回无扩容功能的存储数据的结构体指针，失败返回NULL
 */
fixed_buffer* fixed_buffer_new(const void* data, size_t len);

/**
 * 计算fixed_buffer类型的hash值
 * buf: 需要计算的结构体的指针（如果为NULL直接返回0，不操作）
 * 返回值: 对应的hash值
 */
size_t fixed_buffer_hash(const fixed_buffer* buf);

/**
 * 计算fixed_buffer类型的hash值
 * buf: 需要计算的结构体的指针（如果为NULL直接返回0，不操作）
 * 返回值: 对应的hash值
 */
size_t fixed_buffer_hash_void(const fixed_buffer* buf);

/**
 * 判断两个fixed_buffer的结构体是否相同，相同返回非0，不同返回0
 * buf1: 需要比较的值1（如果为NULL直接返回0）
 * buf2: 需要比较的值2（如果为NULL直接返回0）
 * 返回值: 相同返回非0，不同返回
 */
int fixed_buffer_equal(const fixed_buffer* buf1, const fixed_buffer* buf2);

/**
 * 比较两个fixed_buffer的结构体的大小关系
 * buf1: 需要比较的值1（如果为NULL直接返回0）
 * buf2: 需要比较的值2（如果为NULL直接返回0）
 * 返回值: buf1小于buf2返回负数，buf1等于buf
 */
int fixed_buffer_equal_void(const void* buf1, const void* buf2);

/**
 * 把内部的字符全部转换成小写
 * buf: 需要转换的fixed_buffer
 * 无返回值
 */
void fixed_buffer_to_lower(fixed_buffer* buf);

/**
 * 释放一个无扩容功能的存储数据的结构体内存
 * buf: 需要释放内存的指针
 * 无返回值
 */
void fixed_buffer_free(fixed_buffer* buf);

/**
 * 释放一个无扩容功能的存储数据的结构体内存
 * buf: 需要释放内存的指针
 * 无返回值
 */
void fixed_buffer_free_void(void* buf);

#endif