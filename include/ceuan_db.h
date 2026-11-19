#ifndef CEUAN_DICT_H
#define CEUAN_DICT_H

#include <stdint.h>
#include "fixed_buffer.h"
#include "value_obj.h"
#include "dict.h"

/* 数据库结构体 */
typedef struct ceuan_db
{
    /* 存储数据的字典表 */
    dict* data_dict;
    /* 存储有过期时间的字典表 */
    dict* expire_dict;
    /* 记录数据库中元素的个数 */
    size_t used_num;
} ceuan_db;

/**
 * 创建存储的数据库结构体
 * bucket_num: 内部桶数组的长度
 * 返回值: 创建成功返回数据库的指针，失败返回NULL
 */
ceuan_db* ceuan_db_new(size_t bucket_num);

/**
 * 写入数据到数据库
 * db: 需要操作的数据库指针（如果为NULL直接返回）
 * key: 需要添加键（如果为NULL直接返回）
 * value: 需要添加的值
 * nx: 这个值非0则表示仅key不存在时写入
 * xx: 这个值非0则表示仅key存在时写入
 * expire_ms: 过期时间，单位是毫秒，如果为0表示不设置过期时间
 * 返回值: 返回1表示没有接管了key和value的内存，返回0表示没有操作直接返回，此时外部自行释放对应的内存
 */
int ceuan_db_set_ex(ceuan_db *db, fixed_buffer *key, value_obj *value, int nx, int xx, uint64_t expire_ms);

/**
 * 根据键判断这个键是否存在数据库
 * db: 需要操作的数据库指针（如果为NULL直接返回）
 * key: 需要判断的那个键
 * 返回值: 存在返回非0，不存在返回0
 */
int ceuan_db_exists(ceuan_db* db, fixed_buffer* key);

/**
 * 根据键从数据库中获取对应的值
 * db: 需要操作的数据库指针（如果为NULL直接返回）
 * key: 键
 * 返回值: 如果存在对应的键则返回对应的值，不存在则返回NULL，
 * 但不排除你的value就是NULL，所以不要使用这个方法了判断某一个键是否存在
 */
value_obj* ceuan_db_get(ceuan_db* db, fixed_buffer* key);

/**
 * 获取数据库中所以的键
 * db: 需要操作的数据库指针（如果为NULL直接返回）
 * key_count: 这是一个传出参数，记录这当前这个返回的数组长度（如果为NULL直接返回）
 * 返回值: 包含所有键指针的一个数组，如果没有键则会返回NULL，这个数组的内存外部要自己释放，
 * 但内部元素的内存不要释放
 */
fixed_buffer** ceuan_db_get_all_keys(ceuan_db* db, size_t* key_count);

/**
 * 根据键从数据库中删除对应数据，如果键不存在，则返回1，删除成功返回0
 * db: 需要操作的数据库指针（如果为NULL直接返回）
 * key: 需要删除的数据的键
 * 返回值: 如果键不存在，则返回1，删除成功返回0
 */
int ceuan_db_delete(ceuan_db* db, fixed_buffer* key);

/**
 * 释放数据库的内存
 * db: 需要释放的数据库指针
 * 无返回值
 */
void ceuan_db_free(ceuan_db* db);

#endif