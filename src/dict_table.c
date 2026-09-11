#include <stdlib.h>
#include <stdio.h>
#include "dict_entry.h"
#include "dict_table.h"
#include "utils.h"

/**
 * 实现说明: 申请字典表的内存，并初始化
 */
dict_table* dict_table_new(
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
    dict_table* table = (dict_table*)malloc(sizeof(dict_table));
    if (table == NULL)
    {
        return NULL;
    }
    // 计算实际长度
    bucket_num = util_round_up_pow2(bucket_num);
    // 初始化字典结构体
    table->entries = (dict_entry**)calloc(bucket_num, sizeof(dict_entry*));
    if (table->entries == NULL) 
    {
        free(table);
        return NULL;
    }
    table->bucket_num = bucket_num;
    table->value_type = value_type;
    table->mask = bucket_num - 1;
    table->used_num = 0;
    table->key_equal = key_equal;
    table->key_hash = key_hash;
    table->key_free = key_free;
    table->value_free = value_free;
    return table;
}

/**
 * 实现说明: 先计算当前key的位置，再寻找当前key是否存在，如果存在则释放掉原来的value，存入原来的value
 * 否则创建新的节点，并初始化放入对应的位置
 */
void* dict_table_set(dict_table* table, void* key, void* value) 
{
    if (table == NULL || key == NULL)
    {
        return NULL;
    }
    // 计算当前key应该在哪一个位置
    size_t index = table->key_hash(key) & table->mask;
    // 判断当前的key是否已经，如果已经存在直接替换value
    dict_entry* entry = table->entries[index];
    while (entry != NULL)
    {
        if (table->key_equal != NULL && table->key_equal(key, entry->key))
        {
            dict_entry_set_value(entry, value, table->value_free);
            return entry->key;
        }
        entry = entry->next;
    }
    // 不存在创建新的节点
    dict_entry* new_entry = dict_entry_new(key, value, table->entries[index]);
    if (new_entry == NULL)
    {
        return NULL;
    }
    // 设置对应的位置的新的头节点为新节点
    table->entries[index] = new_entry;
    table->used_num++;
    return key;
}

/**
 * 实现说明: 先计算当前key的位置，再寻找当前key是否存在，如果存在则设置对应的整数值
 * 否则创建新的节点，并初始化放入对应的位置
 */
void dict_table_set_uint64(dict_table* table, void* key, uint64_t uint64_value)
{
    if (table == NULL || key == NULL)
    {
        return;
    }
    size_t index = table->key_hash(key) & table->mask;
    dict_entry* entry = table->entries[index];
    while (entry != NULL)
    {
        if (table->key_equal(key, entry->key))
        {
            dict_entry_set_uint64_value(entry, uint64_value);
            return;
        }
        entry = entry->next;
    }
    // 不存在创建新的节点
    dict_entry* new_entry = dict_entry_new_uint64(key, uint64_value, table->entries[index]);
    if (new_entry == NULL)
    {
        return;
    }
    // 设置对应的位置的新的头节点为新节点
    table->entries[index] = new_entry;
    table->used_num++;
}

/**
 * 添加新的节点
 * new_entry: 新节点的指针
 * 无返回值
 */
void dict_table_add(dict_table* table, dict_entry* new_entry)
{
    if (table == NULL || new_entry == NULL || new_entry->key == NULL)
    {
        return;
    }
    size_t index = table->key_hash(new_entry->key) & table->mask;
    new_entry->next = table->entries[index];
    table->entries[index] = new_entry;
    table->used_num++;
}

/**
 * 实现说明: 计算哈希并计算在哪一个位置，遍历对应的位置如果找到则返回对应value，否则返回NULL
 */
void* dict_table_get(dict_table* table, void* key)
{
    if (table == NULL || key == NULL)
    {
        return NULL;
    }
    size_t index = table->key_hash(key) & table->mask;
    dict_entry* entry = table->entries[index];
    while (entry != NULL)
    {
        if (table->key_equal(key, entry->key))
        {
            return dict_entry_get_value(entry);
        }
        entry = entry->next;
    }
    return NULL;
}

/**
 * 获取字典表中指定键的整数值
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回0）
 * key: 指向键的指针（传入NULL时不操作，直接返回0）
 * 返回值：成功返回整数值，失败返回0
 */
uint64_t dict_table_get_uint64(dict_table* table, void* key)
{
    if (table == NULL || key == NULL)
    {
        return 0;
    }
    size_t index = table->key_hash(key) & table->mask;
    dict_entry* entry = table->entries[index];
    while (entry != NULL)
    {
        if (table->key_equal(key, entry->key))
        {
            return dict_entry_get_uint64_value(entry);
        }
        entry = entry->next;
    }
    return 0;
}

/**
 * 判断某一个键是否存在这个字典表中，存在返回非0，不存在返回0
 * table: 指向字典表结构体的指针（传入NULL时不操作，直接返回NULL）
 * key: 指向键的指针（传入NULL时不操作，直接返回NULL）
 * 返回值: 存在返回非0，不存在返回0
 */
int dict_table_exists(dict_table* table, void* key)
{
    if (table == NULL || key == NULL)
    {
        return 0;
    }
    size_t index = table->key_hash(key) & table->mask;
    dict_entry* entry = table->entries[index];
    while (entry != NULL)
    {
        if (table->key_equal(entry->key, key))
        {
            return 1;
        }
        entry = entry->next;
    }
    return 0;
}

/**
 * 实现说明: 遍历每一个位置，把key放入返回的数组中
 */
void** dict_table_get_all_keys(dict_table* table, size_t* key_count) {
    if (key_count == NULL)
    {
        return NULL;
    }
    if (table == NULL || table->used_num == 0)
    {
        *key_count = 0;
        return NULL;
    }
    void** keys = malloc(sizeof(void*) * table->used_num);
    size_t keys_index = 0;
    if (keys == NULL)
    {
        *key_count = 0;
        return NULL;
    }
    dict_entry* entry = NULL;
    for (size_t i = 0; i < table->bucket_num; i++)
    {
        entry = table->entries[i];
        while (entry != NULL)
        {
            keys[keys_index] = entry->key;
            keys_index++;
            entry = entry->next;
        }
    }
    *key_count = keys_index;
    return keys;
}

/**
 * 实现说明: 计算哈希并计算在哪一个位置，如果是头位置则直接处理，否则遍历对应的位置如果找到则删除并计数减1
 */
int dict_table_delete(dict_table* table, void* key)
{
    if (table == NULL || key == NULL)
    {
        return 1;
    }
    size_t index = table->key_hash(key) & table->mask;
    dict_entry* entry = table->entries[index];
    if (entry != NULL && table->key_equal(entry->key, key))
    {
        dict_entry* delete_entry = entry;
        table->entries[index] = entry->next;
        dict_entry_free(delete_entry, table->value_type, table->key_free, table->value_free);
        table->used_num--;
        return 0;
    }
    while (entry != NULL)
    {
        if (entry->next != NULL && table->key_equal(entry->next->key, key))
        {
            dict_entry* delete_entry = entry->next;
            entry->next = entry->next->next;
            dict_entry_free(delete_entry, table->value_type, table->key_free, table->value_free);
            table->used_num--;
            return 0;
        }
        entry = entry->next;
    }
    return 1;
}

/**
 * 实现说明: 返回指定位置的桶，并将这个桶从这个字典表中断开（注意是只是断开，不会释放内存），并返回这个桶的链表头
 */
dict_entry* dict_table_detach_entry(dict_table *table, size_t bucket_idx)
{
    if (table == NULL || bucket_idx >= table->bucket_num)
    {
        return NULL;
    }
    dict_entry* res_entry = table->entries[bucket_idx];
    table->entries[bucket_idx] = NULL;
    return res_entry;
}

/**
 * 实现说明: 利用两个指针，依次释放字典表中的节点，最后释放整个字典表的内存
 */
void dict_table_free(dict_table* table)
{
    if (table == NULL)
    {
        return;
    }
    dict_entry* entry = NULL;
    dict_entry* next_entry = NULL;
    for (size_t i = 0; i < table->bucket_num; i++)
    {
        entry = table->entries[i];
        if (entry != NULL)
        {
            next_entry = entry->next;
        }
        while (entry != NULL)
        {
            dict_entry_free(entry, table->value_type, table->key_free, table->value_free);
            entry = next_entry;
            if (entry != NULL)
            {
                next_entry = entry->next;
            }
        }
    }
    free(table->entries);
    free(table);
}