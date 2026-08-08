#ifndef DICT_ENTRY_H
#define DICT_ENTRY_H

#include <stdlib.h>
#include "dynamic_buffer.h"

/* 字典条目结构体 */
typedef struct dict_entry {
    dynamic_buffer* key;        /* 键 */
    dynamic_buffer* value;      /* 值 */
    struct dict_entry* next;    /* 指向下一个字典条目结构体的指针 */
} dict_entry;

/*
 * 创建字典条目结构体
 * key: 指向键的指针（传入NULL时直接返回无操作）
 * key_len: 键的长度（必须小于等于key实际长度）
 * value: 指向值的指针（传入NULL时创建一个值为空的条目）
 * value_len: 值的长度（必须小于等于value实际长度）
 * next: 指向下一个字典条目结构体的指针（可为NULL）
 * 返回值: 成功返回指向新创建的字典条目结构体的指针，失败返回NULL
 */
dict_entry* dict_entry_new(const void* key, size_t key_len, const void* value, size_t value_len, dict_entry* next);

/*
 * 设置字典条目结构体中value的值
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回）
 * value: 指向新值的指针（传入NULL时将值设置为空）
 * value_len: 新值的长度（必须小于等于value实际长度）
 * 无返回值
 */
void dict_entry_set_value(dict_entry* entry, const void* value, size_t value_len);

/**
 * 释放字典条目结构体
 * entry: 指向字典条目结构体的指针（传入NULL时不操作，直接返回）
 * 无返回值
 */
void dict_entry_free(dict_entry* entry);

#endif