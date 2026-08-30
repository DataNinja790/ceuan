#include <stdlib.h>

/* 动态数组结构体 */
typedef struct dynamic_array {
    /* 存放元素指针的 */
    void** items;
    /* 数组的实际长度 */
    size_t len;
    /* 最大被访问的下标 */
    size_t max_used_idx;
    /* 释放元素的函数指针 */
    int (*item_free)(void* data);
} dynamic_array;

/**
 * 创建动态数组的结构体
 * len: 数组的初始长度
 * item_free: 释放元素的函数指针
 * 返回值: 成功返回则动态数组的结构体的指针，失败返回NULL
 */
dynamic_array* dynamic_array_new(size_t len, int (*item_free)(void* data));

/**
 * 获取对应下标的元素
 * arr: 需要操作的动态数组结构体指针
 * index: 需要访问的下标
 * 返回值: 存在则返回对应的元素，否则返回NULL
 */
void* dynamic_array_get(dynamic_array* arr, size_t index);

/**
 * 设置对应下标的元素，如果这个位置有元素，则会先释放掉原来元素
 * arr: 需要操作的动态数组结构体指针
 * index: 需要设置的下标
 * new_item: 新的元素
 * 返回值: 成功返回0，失败返回1
 */
int dynamic_array_set(dynamic_array* arr, size_t index, void* new_item);

/**
 * 删除对应位置的元素，把对应位置的元素释放，并把对应位置设置为NULL
 * arr: 需要操作的动态数组结构体指针
 * index: 需要设置的下标
 * 返回值: 成功返回0，失败返回1
 */
int dynamic_array_delete(dynamic_array* arr, size_t index);

/**
 * 释放动态数组结构体的内存
 * arr: 需要释放的动态数组结构体指针
 * 返回值: 成功返回0，失败返回1
 */
int dynamic_array_free(dynamic_array* arr);