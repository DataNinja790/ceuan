#ifndef DICT_ENTRY_H
#define DICT_ENTRY_H

#include <stdlib.h>
#include "dict_value.h"

/* 字典条目结构体 */
typedef struct dict_entry {
    void* key;                  /* 键 */
    dict_value value;           /* 值 */
    struct dict_entry* next;    /* 指向下一个字典条目结构体的指针 */
} dict_entry;

/**
 * 创建字典条目结构体
 * key: 指向键的指针（传入NULL时直接返回无操作）
 * value: 指向值的指针（传入NULL时创建一个值为空的条目）
 * next: 指向下一个字典条目结构体的指针
 * 返回值: 成功返回指向新创建的字典条目结构体的指针，失败返回NULL
 */
dict_entry* dict_entry_new(void* key, void* value, dict_entry* next);

/**
 * 创建字典条目结构体，值为整数类型
 * key: 指向键的指针（传入NULL时直接返回无操作）
 * uint64_value: 整数类型的值
 * next: 指向下一个字典条目结构体的指针
 * 返回值: 成功返回指向新创建的字典条目结构体的指针，失败返回NULL
 */
dict_entry* dict_entry_new_uint64(void* key, uint64_t uint64_value, dict_entry* next);

/**
 * 设置字典条目结构体中value的值
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回）
 * value: 指向新值的指针（传入NULL时将值设置为空，如果value的指针和entry中的一致就直接返回）
 * value_free: 指向释放值的函数指针（可为NULL）
 * 说明: 如果entry中原有的值不为空且value_free不为NULL，则在设置新值之前先调用value_free释放原有的值
 * 返回值: 无
 */
void dict_entry_set_value(dict_entry* entry, void* value, void (*value_free)(void* value));

/**
 * 设置字典条目结构体中value的值为整数类型
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回）
 * int_value: 新的整数值
 * 说明: 直接覆盖原来的值
 * 返回值: 无
 */
void dict_entry_set_uint64_value(dict_entry* entry, uint64_t int_value);

/**
 * 获取字典条目结构体中value的值
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回NULL）
 * 返回值: 成功返回指向值的指针，失败返回NULL（注意这个返回值不要free，返回的就是内部指针）
 */
void* dict_entry_get_value(dict_entry* entry);

/**
 * 获取字典条目结构体中value的整数值
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回0）
 * 返回值: 成功返回整数值，失败返回0
 */
uint64_t dict_entry_get_uint64_value(dict_entry* entry);

/**
 * 释放字典条目结构体
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回）
 * dict_value_type: 指定字典条目结构体中value的类型（指针类型或整数类型）
 * key_free: 指向释放键的函数指针（可为NULL，为NULL则不会释放对应的指针）
 * value_free: 指向释放值的函数指针（可为NULL，为NULL则不会释放对应的指针）
 * 无返回值
 */
void dict_entry_free(
    dict_entry* entry, 
    dict_value_type value_type, 
    void (*key_free)(void* key), 
    void (*value_free)(void* value)
);

#endif