#include <stdlib.h>
#include "dict_entry.h"

dict_entry* dict_entry_new(const void* key, size_t key_len, const void* value, size_t value_len, dict_entry* next) {
    if (key == NULL) {
        return NULL;
    }
    dict_entry* entry = (dict_entry*)malloc(sizeof(dict_entry));
    if (entry == NULL) {
        return NULL;
    }
    entry->key = dynamic_buffer_new(key, key_len);
    if (entry->key == NULL) {
        free(entry);
        return NULL;
    }
    entry->value = dynamic_buffer_new(value, value_len);
    if (entry->value == NULL) {
        dynamic_buffer_free(entry->key);
        free(entry);
        return NULL;
    }
    entry->next = next;
    return entry;
}

void dict_entry_set_value(dict_entry* entry, const void* value, size_t value_len) {
    if (entry == NULL) {
        return;
    }
    entry->value = dynamic_buffer_write(entry->value, value, value_len);
}

void dict_entry_free(dict_entry* entry) {
    if (entry == NULL) {
        return;
    }
    dynamic_buffer_free(entry->key);
    dynamic_buffer_free(entry->value);
    free(entry);
}