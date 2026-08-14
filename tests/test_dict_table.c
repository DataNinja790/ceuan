#include <stdio.h>
#include "dict_table.h"
#include "dynamic_buffer.h"
#include "fixed_buffer.h"
#include "list.h"
#include "value_obj.h"
#include "utils.h"

int key_equal(void* key1, void* key2)
{
    return fixed_buffer_equal(key1,key2);
}

size_t key_hash(void* key)
{
    return fixed_buffer_hash(key);
}

void key_free(void* key)
{
    return fixed_buffer_free(key);
}

int main()
{
    printf("main start\n");
    dict_table* table = dict_table_new(3, key_equal, key_hash, key_free, value_obj_free);
    if (table == NULL)
    {
        return -1;
    }
    printf("table no NULL\n");
    fixed_buffer* key = fixed_buffer_new("123", sizeof("123"));
    value_obj* value = value_obj_new(dynamic_buffer_new("1", sizeof("1")), OBJ_DYNAMIC_BUFFER);
    dict_table_set(table, key, value);
    fixed_buffer* key1 = fixed_buffer_new("1234", sizeof("1234"));
    value_obj* value1 = value_obj_new(dynamic_buffer_new("1", sizeof("1")), OBJ_DYNAMIC_BUFFER);
    dict_table_set(table, key1, value1);
    //printf("%d\n", key_equal(key, key));
    value_obj* get_value = dict_table_get(table, key);
    dynamic_buffer* obj_value = get_value->value;
    util_hex_dump(obj_value->data, obj_value->len);
    size_t keys_count = 0;
    void** keys = dict_table_get_all_keys(table, &keys_count);
    for (size_t i = 0; i < keys_count; i++)
    {
        fixed_buffer* get_key = keys[i];
        util_hex_dump(get_key->data, get_key->len);
    }
    get_value = dict_table_get(table, key1);
    if (get_value == NULL)
    {
        printf("get_value is NULL\n");
    }
    dict_table_delete(table, key);
    fixed_buffer* old_key = fixed_buffer_new("123", sizeof("123"));
    int isKey = dict_table_exists(table, old_key);
    printf("%d\n", isKey);
    fixed_buffer* key2 = fixed_buffer_new("\x00\x00\x00\x00", sizeof("\x00\x00\x00\x00"));
    fixed_buffer* key3 = fixed_buffer_new("\x05", sizeof("\x05"));
    printf("one:%zu\n two: %zu\n", fixed_buffer_hash(key2), fixed_buffer_hash(key3));
    dict_table_free(table);
    return 0;
}