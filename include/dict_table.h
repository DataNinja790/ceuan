#ifndef DICT_TABLE_H
#define DICT_TABLE_H

#include <stdlib.h>
#include <stdint.h>
#include "list.h"
#include "dict_entry.h"

/* 字典表结构体 */
typedef struct dict_table {
    /* 指向字典条目结构体数组的指针 */
    dict_entry** entries;
    /* 字典表值的类型 */
    dict_value_type value_type;
    /* 字典表数组的长度 */
    size_t bucket_num;
    /* 是字典表数组长度减1，默认字典表数组长度是2的整数次幂 */
    size_t mask;
    /* 字典表中有多少元素 */
    size_t used_num;
    /**
     * 判断两个key是否相等的函数指针
     * key1: 指向第一个键的指针
     * key2: 指向第二个键的指针
     * 返回值: 相等返回非零值，不相等返回0
     */
    int (*key_equal)(void* key1, void* key2);
    /**
     * 计算key的哈希值的函数指针
     * key: 指向键的指针
     * 返回值: 返回哈希值
     */
    size_t (*key_hash)(void* key);
    /**
     * 释放键的函数指针（可为NULL，为NULL则不会释放对应的指针）
     * key: 指向键的指针
     * 无返回值
     */
    void (*key_free)(void* key);
    /**
     * 释放值的函数指针（可为NULL，为NULL则不会释放对应的指针）
     * value: 指向值的指针
     * 无返回值
     */
    void (*value_free)(void* value);
} dict_table;

/**
 * 创建字典表
 * bucket_num：字典表存储字典表条目数组的长度（如果传入的不是2的整数次幂，则和寻找下一个比当前数大的2的整数次幂）
 * value_type: 字典表值的类型
 * key_equal: 比较key是否相等的函数指针（不可以为NULL，如果为NULL直接创建失败，返回NULL）
 * key_hash: 计算key的哈希值的函数指针（不可以为NULL，如果为NULL直接创建失败，返回NULL）
 * key_free: 释放key内存的函数指针（如果为NULL则不会主动释放key的内存）
 * value_free: 释放value内存的函数指针（如果为NULL则不会主动释放value的内存）
 * 返回值：成功返回指向新创建的字典表结构体的指针，失败返回NULL
 */
dict_table* dict_table_new(
    size_t bucket_num, 
    dict_value_type value_type,
    int (*key_equal)(void* key1, void* key2), 
    size_t (*key_hash)(void* key),
    void (*key_free)(void* key),
    void (*value_free)(void* value)
);

/*
 * 设置字典表中指定键的值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回）
 * value: 指向值的指针（传入NULL时将值设置为空）
 * 无返回值
 */
void* dict_table_set(dict_table* table, void* key, void* value);

/**
 * 设置字典表中指定键的整数值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回）
 * uint64_value: 新的整数值
 * 无返回值
 */
void dict_table_set_uint64(dict_table* table, void* key, uint64_t uint64_value);

/**
 * 添加新的节点
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * new_entry: 新节点的指针（如果为NULL直接返回，不操作）
 * 无返回值
 */
void dict_table_add(dict_table* table, dict_entry* new_entry);

/*
 * 获取字典表中指定键的值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * 返回值：成功返回指向值的指针，失败返回NULL（注意这个返回值不要free，返回的就是内部指针）
 */
void* dict_table_get(dict_table* table, void* key);

/**
 * 获取字典表中指定键的整数值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回0）
 * key: 指向键的指针（传入NULL时不操作，直接返回0）
 * 返回值：成功返回整数值，失败返回0
 */
uint64_t dict_table_get_uint64(dict_table* table, void* key);

/**
 * 判断某一个键是否存在这个字典表中，存在返回非0，不存在返回0
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * 返回值: 存在返回非0，不存在返回0
 */
int dict_table_exists(dict_table* table, void* key);

/*
 * 获取字典表中所有键的键
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key_count: 指向size_t类型的指针，用于存储字典表中键的数量（传入NULL时不操作，直接返回NULL）
 * 返回值：成功返回指向动态数组的指针，失败返回NULL
 * （注意这个返回值数组必须free，但内部的元素一定不要free，返回的就是内部的指针）
 */
void** dict_table_get_all_keys(dict_table* table, size_t* key_count);

/*
 * 删除字典表中指定键的节点
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针，如果键不存在则没有任何操作（传入NULL时不操作，直接返回NULL）
 * 返回值: 如果键不存在或异常，则返回1，删除成功返回0
 */
int dict_table_delete(dict_table* table, void* key);

/**
 * 返回指定位置的桶，并将这个桶从这个字典表中断开（注意是只是断开，不会释放内存），并返回这个桶的链表头
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * bucket_idx: 桶的下标
 * 返回值: bucket_idx桶的链表头
 */
dict_entry* dict_table_detach_entry(dict_table *table, size_t bucket_idx);

/*
 * 释放字典表
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * 无返回值
 */
void dict_table_free(dict_table* table);

#endif