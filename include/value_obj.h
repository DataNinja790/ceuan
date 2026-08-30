#ifndef VALUE_OBJ_H
#define VALUE_OBJ_H

typedef enum value_type 
{
    /* 不定长字节数据类型 */
    OBJ_DYNAMIC_BUFFER,
    /* 链表类型 */
    OBJ_LIST,
    /* 无符号64位整型 */
    OBJ_UINT64_T
} value_type;

/* 存储value类型的结构体 */
typedef struct value_obj
{
    value_type type;    /* value类型 */
    void* value;        /* value数据 */
} value_obj;

/**
 * 创建一个存储value类型的结构体
 * value: 要存储的value（如果为NULL直接返回NULL，不操作）
 * type: value的类型
 * 返回值: 成功返回创建一个存储value类型的结构体指针，失败返回NULL
 */
value_obj* value_obj_new(void* value, value_type type);

/**
 * 释放一个value_obj类型的内存
 * obj: 需要释放的内存指针（obj一定要是value_obj类型的指针，如果是NULL直接返回）
 * 无返回值
 */
void value_obj_free(void* obj);

#endif