#include <stdio.h>
#include "dict_entry.h"

int main() {
    // /* 测试创建字典条目 */
    // printf("测试创建字典条目, key: name, value: Alice\n");
    // const char key[] = "name";
    // const char value[] = "Alice";
    // dict_entry* entry = dict_entry_new(key, value, NULL);
    // if (entry == NULL) {
    //     printf("Failed to create dict_entry\n");
    //     return -1;
    // }
    // printf("创建成功, key: %s, value: %s\n\n", (char*)entry->key->data, (char*)entry->value->data);

    // /* 测试设置字典条目值 */
    // printf("测试设置字典条目值, key: name, value: Bob\n");
    // const char new_value[] = "Bob";
    // dict_entry_set_value(entry, new_value, sizeof(new_value));
    // printf("设置成功, key: %s, value: %s\n\n", (char*)entry->key->data, (char*)entry->value->data);

    // /* 测试设置字典条目的值是NULL */
    // printf("测试设置字典条目的值是NULL\n");
    // dict_entry_set_value(entry, NULL, 0);
    // printf("设置成功, key: %s, value: %s\n\n", (char*)entry->key->data, (char*)entry->value);

    // /* 测试创建字典条目是传入的key为NULL */
    // printf("测试创建字典条目是传入的key为NULL\n");
    // dict_entry* null_entry = dict_entry_new(NULL, 0, value, sizeof(value), NULL);
    // if (null_entry == NULL) {
    //     printf("成功处理key为NULL的情况\n\n");
    // }

    // /* 测试创建字典条目是传入的value为NULL */
    // printf("测试创建字典条目是传入的value为NULL\n");
    // dict_entry* null_value_entry = dict_entry_new(key, sizeof(key), NULL, 0, NULL);
    // if (null_value_entry != NULL) {
    //     printf("创建成功, key: %s, value: %s\n", (char*)null_value_entry->key->data, (char*)null_value_entry->value);
    //     dict_entry_free(null_value_entry);
    // }

    // /* 释放字典条目 */
    // dict_entry_free(entry);

    return 0;
}