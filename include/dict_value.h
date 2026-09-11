#ifndef DICT_VALUE_H
#define DICT_VALUE_H

#include <stdint.h>

typedef enum dict_value_type {
    DICT_ENTRY_VALUE_TYPE_PTR,      /* 指针类型的值 */
    DICT_ENTRY_VALUE_TYPE_UINT64    /* 无符号64位整数类型的值 */
} dict_value_type;

/* 字典表值联合体 */
typedef union dict_value {
    void* ptr_value;            /* 指针类型的值 */
    uint64_t uint64_value;      /* 无符号64位整数类型的值 */
} dict_value;

#endif 