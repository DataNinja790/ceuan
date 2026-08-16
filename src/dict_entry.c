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
    entry->value = value;
    entry->next = next;
    return entry;
}

/**
 * 实现说明: 设置字典条目结构体中value的值，如果传入的entry为NULL则直接返回，
 * 如果entry中原有的值不为空且value_free不为NULL，则在设置新值之前先调用value_free释放原有的值，
 * 然后将entry中的value设置为传入的value
 */
void dict_entry_set_value(dict_entry* entry, void* value, void (*value_free)(void* value)) {
    if (entry == NULL || entry->value == value) {
        return;
    }
    if (entry->value != NULL && value_free != NULL) {
        value_free(entry->value);
    }
    entry->value = value;
}

/**
 * 实现说明: 释放字典条目结构体，如果传入的entry为NULL则直接返回，
 * 如果key_free不为NULL则调用key_free释放entry中的key，
 * 如果value_free不为NULL则调用value_free释放entry中的value，
 * 最后释放entry本身的内存空间
 */
void dict_entry_free(dict_entry* entry, void (*key_free)(void* key), void (*value_free)(void* value)) {
    if (entry == NULL) {
        return;
    }
    if (key_free != NULL) {
        key_free(entry->key);
    }
    if (value_free != NULL) {
        value_free(entry->value);
    }
    free(entry);
}