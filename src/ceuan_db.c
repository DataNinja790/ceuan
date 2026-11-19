#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "ceuan_db.h"
#include "dict.h"
#include "fixed_buffer.h"
#include "value_obj.h"
#include "utils.h"

/**
 * 实现说明: 直接调用fixed_buffer_equal
 */
static int key_equal(void* key1, void* key2)
{
    return fixed_buffer_equal(key1, key2);
}

/**
 * 实现说明: 直接调用fixed_buffer_hash
 */
static size_t key_hash(void* key)
{
    return fixed_buffer_hash(key);
}

/**
 * 实现说明: 直接调用fixed_buffer_free
 */
static void key_free(void* key)
{
    fixed_buffer_free(key);
}

/**
 * 实现说明: 判断当前键是否过期，如果过期则删除并返回1，否则返回0
 */
static int ceuan_db_expire_if_needed(ceuan_db* db, fixed_buffer* key)
{
    if (db == NULL || key == NULL || !dict_exists(db->expire_dict, key))
    {
        return 0;
    }
    uint64_t now = util_get_current_ms();
    uint64_t key_expire_time = dict_get_uint64(db->expire_dict, key);
    if (key_expire_time <= now)
    {
        ceuan_db_delete(db, key);
        return 1;
    }
    return 0;
}

/**
 * 实现说明: 创建存储的数据库结构体并初始化
 */
ceuan_db* ceuan_db_new(size_t bucket_num)
{
    ceuan_db* db = malloc(sizeof(ceuan_db));
    if (db == NULL)
    {
        return NULL;
    }
    db->data_dict = dict_new(bucket_num, DICT_ENTRY_VALUE_TYPE_PTR, key_equal, key_hash, key_free, value_obj_free);
    if (db->data_dict == NULL)
    {
        free(db);
        return NULL;
    }
    db->expire_dict = dict_new(bucket_num, DICT_ENTRY_VALUE_TYPE_UINT64, key_equal, key_hash, NULL, value_obj_free);
    if (db->expire_dict == NULL)
    {
        free(db->data_dict);
        free(db);
        return NULL;
    }
    db->used_num = 0;
    return db;
}

/**
 * 实现说明: 如果nx或xx非0，则先判断对应的key是否满足条件，不满足直接返回，然后在调用dict的函数写入数据
 * 如果expire_ms不是0则再设置key的过期时间
 */
int ceuan_db_set_ex(ceuan_db *db, fixed_buffer *key, value_obj *value, int nx, int xx, uint64_t expire_ms)
{
    if (db == NULL || key == NULL)
    {
        return 0;
    }
    ceuan_db_expire_if_needed(db, key);
    const int exists = dict_exists(db->data_dict, key);
    if (nx && exists)
    {
        return 0;
    }
    if (xx && !exists)
    {
        return 0;
    }
    fixed_buffer* dict_key = dict_set(db->data_dict, key, value);
    if (expire_ms == 0) {
        dict_delete(db->expire_dict, key);
    }
    if (expire_ms > 0)
    {
        dict_set_uint64(db->expire_dict, dict_key, util_get_current_ms() + expire_ms);
    }
    if (!exists)
    {
        db->used_num++;
    }
    else
    {
        fixed_buffer_free(key);
    }
    return 1;
}

/**
 * 实现说明: 先判断当前要查询的key是否因为过期删除，如果删除直接返回0，否则根据键从数据库中查询是否存在
 */
int ceuan_db_exists(ceuan_db* db, fixed_buffer* key)
{
    if (db == NULL || key == NULL || ceuan_db_expire_if_needed(db, key))
    {
        return 0;
    }
    return dict_exists(db->data_dict, key);
}

/**
 * 实现说明: 先判断当前要查询的key是否因为过期删除，如果删除直接返回NULL，否则根据键从数据库中获取对应的值
 */
value_obj* ceuan_db_get(ceuan_db* db, fixed_buffer* key)
{
    if (db == NULL || key == NULL || ceuan_db_expire_if_needed(db, key))
    {
        return NULL;
    }
    return dict_get(db->data_dict, key);
}

/**
 * 实现说明: 先获取所有的键，然后依次调用ceuan_db_expire_if_needed来判断是否过期，最后把没有过期的key保存并返回
 */
fixed_buffer** ceuan_db_get_all_keys(ceuan_db* db, size_t* key_count)
{
    if (db == NULL || key_count == NULL)
    {
        return NULL;
    }
    size_t keys_count = 0;
    void** keys = dict_get_all_keys(db->data_dict, &keys_count);
    if (keys == NULL || keys_count == 0)
    {
        *key_count = 0;
        return NULL;
    }
    fixed_buffer** res_keys = malloc(sizeof(fixed_buffer*) * keys_count);
    if (res_keys == NULL)
    {
        free(keys);
        return NULL;
    }
    size_t res_keys_count = 0;
    for (size_t i = 0; i < keys_count; i++)
    {
        if (!ceuan_db_expire_if_needed(db, keys[i]))
        {
            res_keys[res_keys_count] = keys[i];
            res_keys_count++;
        }
    }
    *key_count = res_keys_count;
    free(keys);
    return res_keys;
}

/**
 * 实现说明: 根据键分别从两个字典表中删除数据，并减1元素个数
 */
int ceuan_db_delete(ceuan_db* db, fixed_buffer* key)
{
    if (db == NULL || key == NULL)
    {
        return 1;
    }
    // 先删不拥有 key 的那张表
    dict_delete(db->expire_dict, key);
    const int data_ret = dict_delete(db->data_dict, key);
    if (data_ret == 0)
    {
        db->used_num--;
        return 0;
    }
    return 1;
}

/**
 * 实现说明: 先释放db中的两个字典表，然后释放整个结构体的内存
 */
void ceuan_db_free(ceuan_db* db)
{
    if (db == NULL)
    {
        return;
    }
    dict_free(db->data_dict);
    dict_free(db->expire_dict);
    free(db);
}