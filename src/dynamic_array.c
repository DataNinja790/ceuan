#include "dynamic_array.h"

static int reserve(dynamic_array* arr, size_t new_len)
{
    if (arr == NULL)
    {
        return 1;
    }
    void** new_items = realloc(arr->items, new_len);
    if (new_items == NULL)
    {
        return 1;
    }
    arr->items = new_items;
    arr->len = new_len;
}

dynamic_array* dynamic_array_new(size_t len, int (*item_free)(void* data))
{
    dynamic_array* arr = malloc(sizeof(dynamic_array));
    if (arr == NULL)
    {
        return NULL;
    }
    arr->items = malloc(sizeof(void*) * len);
    if (arr->items == NULL)
    {
        free(arr);
        return NULL;
    }
    arr->len = len;
    arr->item_free = item_free;
    arr->max_used_idx = -1;
    return arr;
}

void* dynamic_array_get(dynamic_array* arr, size_t index)
{
    if (arr->len <= index)
    {
        return NULL;
    }
    return arr->items[index];
}

int dynamic_array_set(dynamic_array* arr, size_t index, void* new_item)
{
    if (arr->len <= index)
    {
        reserve(arr, index + 10);
    }
    if (arr->items[index] != NULL && arr->item_free != NULL)
    {
        arr->item_free(arr->items[index]);
    }
    arr->items[index] = new_item;
    if (arr->max_used_idx < index)
    {
        arr->max_used_idx = index;
    }
    return 0;
}

int dynamic_array_delete(dynamic_array* arr, size_t index)
{
    if (arr == NULL || arr->len <= index)
    {
        return 1;
    }
    if (arr->items[index] != NULL && arr->item_free != NULL)
    {
        arr->item_free(arr->items[index]);
    }
    arr->items[index] = NULL;
    return 0;
}

int dynamic_array_free(dynamic_array* arr)
{
    if (arr == NULL)
    {
        return 1;
    }
    if (arr->item_free != NULL)
    {
        for (size_t i = 0; i < arr->len; i++)
        {
            if (arr->items[i] != NULL)
            {
                arr->item_free(arr->items[i]);
            }
        }
    }
    free(arr);
}