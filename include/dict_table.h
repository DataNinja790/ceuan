#ifndef DICT_TABLE_H
#define DICT_TABLE_H

#include <stdlib.h>
#include "dict_entry.h"
#include "dynamic_buffer.h"

/* 字典表结构体 */
typedef struct dict_table {
    dict_entry** entries;   /* 指向字典条目结构体数组的指针 */
    size_t bucket_num;      /* 字典表数组的长度 */
    size_t used_num;        /* 字典表中有多少元素 */
} dict_table;

/*
 * 创建字典表
 * bucket_num：字典表存储字典表条目数组的长度
 * 返回值：成功返回指向新创建的字典表结构体的指针，失败返回NULL
 */
dict_table* dict_table_new(size_t bucket_num);

/*
 * 哈希函数
 * key: 指向键的指针
 * key_len: 键的长度
 * bucket_num: 字典表存储字典表条目数组的长度
 * 返回值: 返回哈希值
 */
size_t dict_table_hash(const void* key, size_t key_len, size_t bucket_num);

/*
 * 设置字典表中指定键的值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回）
 * key_len: 键的长度（必须小于等于key实际长度）
 * value: 指向值的指针（传入NULL时将值设置为空）
 * value_len: 值的长度（必须小于等于value实际长度）
 * 无返回值
 */
void dict_table_set(dict_table* table, const void* key, size_t key_len, const void* value, size_t value_len);

/*
 * 获取字典表中指定键的值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * key_len: 键的长度（必须小于等于key实际长度）
 * 返回值：成功返回指向值的指针，失败返回NULL（注意这个返回值不要free，返回的就是内部指针）
 */
dynamic_buffer* dict_table_get(dict_table* table, const void* key, size_t key_len);

/*
 * 获取字典表中所有键的键
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key_count: 指向size_t类型的指针，用于存储字典表中键的数量（传入NULL时不操作，直接返回NULL）
 * 返回值：成功返回指向动态数组的指针，失败返回NULL
 * （注意这个返回值数组必须free，但内部的元素一定不要free，返回的就是内部的指针）
 */
dynamic_buffer** dict_table_get_all_keys(dict_table* table, size_t* key_count);

/*
 * 删除字典表中指定键的值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * key_len: 键的长度（必须小于等于key实际长度）
 * 无返回值
 */
void dict_table_delete(dict_table* table, const void* key, size_t key_len);

/*
 * 释放字典表
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * 无返回值
 */
void dict_table_free(dict_table* table);

#endif