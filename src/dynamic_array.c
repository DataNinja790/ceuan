#include <stdio.h>
#include "dynamic_array.h"

/**
 * 实现说明: 
 * 内部扩容预留函数，为动态数组预分配指定容量new_len的内存空间；
 * 扩容后将新增下标区间[old_len, new_len)全部初始化为NULL，避免野指针；
 * 参数arr为动态数组实例，new_len为目标总容量；
 * 返回0代表扩容成功，返回1代表入参为空或内存分配失败。
 */
static int reserve(dynamic_array* arr, size_t new_len)
{
    if (arr == NULL)
    {
        return 1;
    }
    const size_t old_len = arr->len;
    void** new_items = realloc(arr->items, sizeof(void*) * new_len);
    if (new_items == NULL)
    {
        return 1;
    }
    for (size_t i = old_len; i < new_len; i++)
    {
        new_items[i] = NULL;
    }
    arr->items = new_items;
    arr->len = new_len;
    return 0;
}

/**
 * 实现说明: 
 * 动态数组构造函数，创建并初始化动态数组实例；
 * len为数组初始总容量，item_free为元素自定义释放回调函数，可为NULL；
 * 使用calloc分配元素指针内存，自动全部置NULL，无需手动填充空指针；
 * max_used_idx初始化为0，记录当前数组被使用过的最大下标；
 * 内存分配失败时会主动释放已申请的数组头内存，避免内存泄漏；
 * 返回创建完成的动态数组指针，内存不足时返回NULL。
 */
dynamic_array* dynamic_array_new(size_t len, int (*item_free)(void* data))
{
    dynamic_array* arr = malloc(sizeof(dynamic_array));
    if (arr == NULL)
    {
        return NULL;
    }
    arr->items = calloc(len, sizeof(void*));
    if (arr->items == NULL)
    {
        free(arr);
        return NULL;
    }
    arr->len = len;
    arr->item_free = item_free;
    arr->max_used_idx = 0;
    return arr;
}

/**
 * 实现说明: 
 * 根据下标读取数组中存储的元素指针；
 * 校验下标合法性，若下标超出数组总容量则直接返回NULL；
 * 参数arr为动态数组实例，index为目标读取下标；
 * 合法下标返回对应存储的元素指针，下标越界返回NULL。
 */
void* dynamic_array_get(dynamic_array* arr, size_t index)
{
    if (arr->len <= index)
    {
        return NULL;
    }
    return arr->items[index];
}

/**
 * 实现说明: 
 * 向指定下标写入元素指针，支持自动扩容逻辑；
 * 当下标超出当前数组容量时，调用reserve扩容至index+10，预留缓冲减少频繁扩容；
 * 若该下标原有存在元素且注册了释放回调，先调用回调释放旧元素内存，防止泄漏；
 * 写入完成后更新max_used_idx，记录数组占用的最大下标；
 * 参数arr为动态数组实例，index为写入下标，new_item为待存入元素指针；
 * 函数固定返回0，代表写入操作完成。
 */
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

/**
 * 实现说明: 
 * 删除指定下标的元素，仅将对应指针置空，不移动其他元素；
 * 先校验数组实例与下标合法性，数组为空或下标越界直接返回失败码；
 * 若下标存在有效元素且注册释放回调，调用回调释放该元素内存；
 * 参数arr为动态数组实例，index为待删除元素下标；
 * 返回0代表删除成功，返回1代表入参非法或下标越界。
 */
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

/**
 * 实现说明: 
 * 动态数组整体销毁释放函数，逐层释放全部资源；
 * 若注册了元素释放回调，遍历全部下标释放每一个有效元素，避免元素内存泄漏；
 * 依次释放存储元素指针的items数组、动态数组头部结构体；
 * 参数arr为待销毁的动态数组实例；
 * 返回0代表释放完成，返回1代表传入空指针无操作。
 */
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
    free(arr->items);
    free(arr);
    return 0;
}
