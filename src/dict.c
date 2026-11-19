#include <stdlib.h>
#include "dict_table.h"
#include "dict_entry.h"
#include "dict.h"

/**
 * 实现说明: 迁移0号字典表中的rehash_idx桶到1号字典表
 */
static void dict_rehash_one_bucket(dict* d)
{
    if (d == NULL || d->rehash_index >= d->table[0]->bucket_num || d->table[1] == NULL)
    {
        return;
    }
    dict_entry* entry = dict_table_detach_entry(d->table[0], d->rehash_index);
    dict_entry* next_entry = NULL;
    if (entry != NULL)
    {
        next_entry = entry->next;
    }
    while (entry != NULL)
    {
        dict_table_add(d->table[1], entry);
        entry = next_entry;
        if (entry != NULL)
        {
            next_entry = entry->next;
        }
    }
}

/**
 * 实现说明: 检测当前dict是否需要扩容，如果需要则调用dict_rehash_one_bucket并更新结构体，
 * 如果已经迁移完成则释放0号字典表并将1号字典表放到0号字典表结束迁移
 */
static void dict_rehash_check_step(dict* d)
{
    // 判断是否需要扩容，当0号字典表中元素除0号字典表中桶的数量（数组长度）大于等于负载因子时触发扩容
    if (d->table[0]->used_num / d->table[0]->bucket_num >= 1 && d->rehash_index == d->table[0]->bucket_num)
    {
        d->table[1] = dict_table_new(
            d->table[0]->bucket_num * 2, 
            d->value_type, 
            d->key_equal, 
            d->key_hash, 
            d->key_free, 
            d->value_free
        );
        if (d->table[1] == NULL)
        {
            return;
        }
        d->rehash_index = 0;
    }
    // 当前不需要扩容，直接返回
    if (d->rehash_index == d->table[0]->bucket_num)
    {
        return;
    }
    // 需要扩容，执行扩容并使rehash_index加1
    dict_rehash_one_bucket(d);
    d->rehash_index++;
    // 扩容完成，0号字典表中的已经全部迁移到1号字典表中，并执行收尾工作
    if (d->rehash_index == d->table[0]->bucket_num)
    {
        // 释放0号字典表的内存
        dict_table_free(d->table[0]);
        // 将1号字典表放到0号位置变成0号字典表
        d->table[0] = d->table[1];
        // 将1号位置设置为NULL
        d->table[1] = NULL;
        // 同时更新我rehash_index为新0号字典表的长度，为下一次扩容准备
        d->rehash_index = d->table[0]->bucket_num;
    }
}

/**
 * 实现说明: 创建对应的结构体，并初始化结构体内容
 */
dict* dict_new(
    size_t bucket_num,
    dict_value_type value_type,
    int (*key_equal)(void* key1, void* key2), 
    size_t (*key_hash)(void* key),
    void (*key_free)(void* key),
    void (*value_free)(void* value)
)
{
    if (key_equal == NULL || key_hash == NULL)
    {
        return NULL;
    }
    dict* d = malloc(sizeof(dict));
    if (d == NULL)
    {
        return NULL;
    }
    d->table[0] = dict_table_new(bucket_num, value_type, key_equal, key_hash, key_free, value_free);
    d->table[1] = NULL;
    d->value_type = value_type;
    d->rehash_index = d->table[0]->bucket_num;
    d->key_equal = key_equal;
    d->key_hash = key_hash;
    d->key_free = key_free;
    d->value_free = value_free;
    return d;
}

/**
 * 实现说明: 如果不在扩容中，则直接在0号字典表中设置字典表中指定键的值，在扩容时，先判断
 * 0号字典表中是否存在，存在则调用0号字典表的设置修改，否则调1号字典的
 */
void* dict_set(dict* d, void* key, void* value)
{
    if (d == NULL || key == NULL)
    {
        return NULL;
    }
    dict_rehash_check_step(d);
    if (d->table[0] != NULL && d->rehash_index == d->table[0]->bucket_num)
    {
        return dict_table_set(d->table[0], key, value);
    }
    else
    {
        if (d->table[0] != NULL && dict_table_exists(d->table[0], key))
        {
            return dict_table_set(d->table[0], key, value);
        }
        else if (d->table[1] != NULL)
        {
            return dict_table_set(d->table[1], key, value);
        }
    }
    return NULL;
}

/**
 * 实现说明: 如果不在扩容中，则直接在0号字典表中设置字典表中指定键的整数值，在扩容时，先判断
 * 0号字典表中是否存在，存在则调用0号字典表
 */
void dict_set_uint64(dict* d, void* key, uint64_t uint64_value)
{
    if (d == NULL || key == NULL)
    {
        return;
    }
    dict_rehash_check_step(d);
    if (d->table[0] != NULL && d->rehash_index == d->table[0]->bucket_num)
    {
        dict_table_set_uint64(d->table[0], key, uint64_value);
    }
    else
    {
        if (d->table[0] != NULL && dict_table_exists(d->table[0], key))
        {
            dict_table_set_uint64(d->table[0], key, uint64_value);
        }
        else if (d->table[1] != NULL)
        {
            dict_table_set_uint64(d->table[1], key, uint64_value);
        }
    }
}

/**
 * 实现说明: 先0号字典表中获取字典表中指定键的值，如果不存在，在去1号字典表中获取
 */
void* dict_get(dict* d, void* key)
{
    if (d == NULL || key == NULL)
    {
        return NULL;
    }
    dict_rehash_check_step(d);
    if (dict_table_exists(d->table[0], key))
    {
        return dict_table_get(d->table[0], key);
    }
    return dict_table_get(d->table[1], key);
}

/**
 * 实现说明: 先0号字典表中获取字典表中指定键的整数值，如果不存在，在去1号字典表中获取
 */
uint64_t dict_get_uint64(dict* d, void* key)
{
    if (d == NULL || key == NULL)
    {
        return 0;
    }
    dict_rehash_check_step(d);
    if (dict_table_exists(d->table[0], key))
    {
        return dict_table_get_uint64(d->table[0], key);
    }
    return dict_table_get_uint64(d->table[1], key);
}

/**
 * 实现说明: 分别去两个字典表中查找，如果有一个存在返回1，否则返回0
 */
int dict_exists(dict* d, void* key)
{
    if (d == NULL || key == NULL)
    {
        return 0;
    }
    dict_rehash_check_step(d);
    return dict_table_exists(d->table[0], key) || dict_table_exists(d->table[1], key);
}

/*
 * 实现说明: 分别获取0号字典表和1号字典表中的所以键，然后再汇总返回
 */
void** dict_get_all_keys(dict* d, size_t* key_count)
{
    if (d == NULL || key_count == NULL)
    {
        return NULL;
    }
    dict_rehash_check_step(d);
    size_t keys_dict0_count = 0;
    size_t keys_dict1_count = 0;
    void** keys_dict0 = dict_table_get_all_keys(d->table[0], &keys_dict0_count);
    void** keys_dict1 = dict_table_get_all_keys(d->table[1], &keys_dict1_count);
    if ((keys_dict0_count + keys_dict1_count) == 0)
    {
        *key_count = 0;
        return NULL;
    }
    void** keys = malloc(sizeof(void*) * (keys_dict0_count + keys_dict1_count));
    if (keys == NULL)
    {
        return NULL;
    }
    if (keys_dict0 != NULL)
    {
        for (size_t i = 0; i < keys_dict0_count; i++)
        {
            keys[i] = keys_dict0[i];
        }
    }
    if (keys_dict1 != NULL)
    {
        for (size_t i = 0; i < keys_dict1_count; i++)
        {
            keys[keys_dict0_count + i] = keys_dict1[i];
        }
    }
    *key_count = keys_dict0_count + keys_dict1_count;
    free(keys_dict0);
    free(keys_dict1);
    return keys;
}

/*
 * 实现说明: 直接去0号字典表和1号字典表中删除字典表中指定键的节点
 */
int dict_delete(dict* d, void* key)
{
    if (d == NULL || key == NULL)
    {
        return 1;
    }
    dict_rehash_check_step(d);
    if (dict_table_delete(d->table[0], key) == 0)
    {
        return 0;
    }
    if (d->table[1] != NULL)
    {
        return dict_table_delete(d->table[1], key);
    }
    return 1;
}

/*
 * 实现说明: 分别释放0号字典表和1号字典表，最后释放整个结构体的内存
 */
void dict_free(dict* d)
{
    if (d == NULL)
    {
        return;
    }
    dict_table_free(d->table[0]);
    dict_table_free(d->table[1]);
    free(d);
}