#include <stdlib.h>
#include <stdio.h>
#include "dict_entry.h"

/**
 * 实现说明: 创建字典条目结构体，如果传入的key为NULL则直接返回NULL，
 * 如果内存分配失败也返回NULL，否则返回指向新创建的字典条目结构体的指针
 */
dict_entry* dict_entry_new(void* key, void* value, dict_entry* next) 
{
    if (key == NULL) 
    {
        return NULL;
    }
    dict_entry* entry = (dict_entry*)malloc(sizeof(dict_entry));
    if (entry == NULL) 
    {
        return NULL;
    }
    entry->key = key;
    entry->value.ptr_value = value;
    entry->next = next;
    return entry;
}

/**
 * 创建字典条目结构体，值为整数类型
 * key: 指向键的指针（传入NULL时直接返回无操作）
 * uint64_value: 整数类型的值
 * next: 指向下一个字典条目结构体的指针
 * 返回值: 成功返回指向新创建的字典条目结构体的指针，失败返回NULL
 */
dict_entry* dict_entry_new_uint64(void* key, uint64_t uint64_value, dict_entry* next)
{
    if (key == NULL) 
    {
        return NULL;
    }
    dict_entry* entry = (dict_entry*)malloc(sizeof(dict_entry));
    if (entry == NULL) 
    {
        return NULL;
    }
    entry->key = key;
    entry->value.uint64_value = uint64_value;
    entry->next = next;
    return entry;
}

/**
 * 实现说明: 设置字典条目结构体中value的值，如果传入的entry为NULL则直接返回，
 * 如果entry中原有的值不为空且value_free不为NULL，则在设置新值之前先调用value_free释放原有的值，
 * 然后将entry中的value设置为传入的value
 */
void dict_entry_set_value(dict_entry* entry, void* value, void (*value_free)(void* value))
{
    if (entry == NULL || entry->value.ptr_value == value)
    {
        return;
    }
    if (entry->value.ptr_value != NULL && value_free != NULL)
    {
        value_free(entry->value.ptr_value);
    }
    entry->value.ptr_value = value;
}

/**
 * 实现说明: 设置字典条目结构体中value的值为整数类型，如果传入的entry为NULL则直接返回，
 * 直接覆盖原来的值
 */
void dict_entry_set_uint64_value(dict_entry* entry, uint64_t uint64_value)
{
    if (entry == NULL)
    {
        return;
    }
    entry->value.uint64_value = uint64_value;
}

/**
 * 实现说明: 获取字典条目结构体中value的值，如果传入的entry为NULL则直接返回NULL，
 * 否则返回指向entry中value的指针
 */
void* dict_entry_get_value(dict_entry* entry) 
{
    if (entry == NULL) 
    {
        return NULL;
    }
    return entry->value.ptr_value;
}

/**
 * 实现说明: 获取字典条目结构体中value的整数值，如果传入的entry为NULL则直接返回0，
 * 否则返回entry中value的整数值
 */
uint64_t dict_entry_get_uint64_value(dict_entry* entry)
{
    if (entry == NULL) 
    {
        return 0;
    }
    return entry->value.uint64_value;
}

/**
 * 实现说明: 释放字典条目结构体，如果传入的entry为NULL则直接返回，
 * 如果key_free不为NULL则调用key_free释放entry中的key，
 * 如果value_free不为NULL则调用value_free释放entry中的value，
 * 最后释放entry本身的内存空间
 */
void dict_entry_free(
    dict_entry* entry, 
    dict_value_type value_type, 
    void (*key_free)(void* key), 
    void (*value_free)(void* value)
) 
{
    if (entry == NULL) 
    {
        return;
    }
    if (key_free != NULL) 
    {
        key_free(entry->key);
    }
    if (value_type == DICT_ENTRY_VALUE_TYPE_PTR && value_free != NULL)
    {
        value_free(entry->value.ptr_value);
    }
    free(entry);
}