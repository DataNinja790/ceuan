#ifndef DIST_H
#define DIST_H

#include <stdlib.h>
#include "dict_value.h"
#include "dict_table.h"

/* 有扩容功能的完整字典表 */
typedef struct dict
{
    /* 存储数据的字典表，0号字典表是常用的，1号字典表是容量不足是扩容时使用 */
    dict_table* table[2];
    /* 字典表值的类型 */
    dict_value_type value_type;
    /* 如果是等于0号字典表中的长度则表示当前不需要扩容，否则说明需要把0号字典表的rehash_index位置的桶迁移到1号字典表中 */
    size_t rehash_index;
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
} dict;

/**
 * 创建完整字典表
 * bucket_num：字典表存储字典表条目数组的长度
 * key_equal: 比较key是否相等的函数指针（不可以为NULL，如果为NULL直接创建失败，返回NULL）
 * key_hash: 计算key的哈希值的函数指针（不可以为NULL，如果为NULL直接创建失败，返回NULL）
 * key_free: 释放key内存的函数指针（如果为NULL则不会主动释放key的内存）
 * value_free: 释放value内存的函数指针（如果为NULL则不会主动释放value的内存）
 * 返回值：成功返回指向新创建的字典表结构体的指针，失败返回NULL
 */
dict* dict_new(
    size_t bucket_num, 
    dict_value_type value_type,
    int (*key_equal)(void* key1, void* key2), 
    size_t (*key_hash)(void* key),
    void (*key_free)(void* key),
    void (*value_free)(void* value)
);


/*
 * 设置字典表中指定键的值
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回）
 * value: 指向值的指针（传入NULL时将值设置为空）
 * 无返回值
 */
void* dict_set(dict* d, void* key, void* value);

/**
 * 设置字典表中指定键的整数值
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针（传入NULL时不操作，直接返回）
 * uint64_value: 新的整数值
 * 无返回值
 */
void dict_set_uint64(dict* d, void* key, uint64_t uint64_value);

/*
 * 获取字典表中指定键的值
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * 返回值：成功返回指向值的指针，失败返回NULL（注意这个返回值不要free，返回的就是内部指针）
 */
void* dict_get(dict* d, void* key);

/**
 * 获取字典表中指定键的整数值
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回0）
 * key: 指向键的指针（传入NULL时不操作，直接返回0）
 * 返回值：成功返回整数值，失败返回0
 */
uint64_t dict_get_uint64(dict* d, void* key);

/**
 * 判断某一个键是否存在这个字典表中，存在返回非0，不存在返回0
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * 返回值: 存在返回非0，不存在返回0
 */
int dict_exists(dict* d, void* key);

/*
 * 获取字典表中所有的键
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key_count: 指向size_t类型的指针，用于存储字典表中键的数量（传入NULL时不操作，直接返回NULL）
 * 返回值：成功返回指向动态数组的指针，失败返回NULL
 * （注意这个返回值数组必须free，但内部的元素一定不要free，返回的就是内部的指针）
 */
void** dict_get_all_keys(dict* d, size_t* key_count);

/*
 * 删除字典表中指定键的节点
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * key: 指向键的指针，如果传入的NULL不存在则没有操作（传入NULL时不操作，直接返回NULL）
 * 返回值: 如果键不存在或异常，则返回1，删除成功返回0
 */
int dict_delete(dict* d, void* key);

/*
 * 释放字典表
 * d: 指向字典表结构体的指针（传入NULL时不操作，直接返回）
 * 无返回值
 */
void dict_free(dict* d);

#endif