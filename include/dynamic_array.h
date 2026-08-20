#include <stdlib.h>

typedef struct dynamic_array {
    void** items;
    size_t len;
    size_t max_used_idx;
    int (*item_free)(void* data);
} dynamic_array;

dynamic_array* dynamic_array_new(size_t len, int (*item_free)(void* data));

void* dynamic_array_get(dynamic_array* arr, size_t index);

int dynamic_array_set(dynamic_array* arr, size_t index, void* new_item);

int dynamic_array_delete(dynamic_array* arr, size_t index);

int dynamic_array_free(dynamic_array* arr);