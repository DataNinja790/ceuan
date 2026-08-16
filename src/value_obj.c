#include <stdlib.h>
#include "value_obj.h"
#include "dynamic_buffer.h"
#include "list.h"

/**
 * 实现说明: 创建一个存储value类型的结构体value_obj并初始化
 */
value_obj* value_obj_new(void* value, value_type type)
{
    if (value == NULL)
    {
        return NULL;
    }
    value_obj* obj = (value_obj*)malloc(sizeof(value_obj));
    if (obj == NULL)
    {
        return NULL;
    }
    obj->type = type;
    obj->value = value;
    return obj;
}

/**
 * 实现说明: 根据类型调用对应类型的free函数释放value，然后再释放结构体的内存
 */
void value_obj_free(void* obj)
{
    if (obj == NULL)
    {
        return;
    }
    value_obj* free_obj = (value_obj*)obj;
    if (free_obj->type == OBJ_DYNAMIC_BUFFER)
    {
        dynamic_buffer_free((dynamic_buffer*)free_obj->value);
    }
    else if (free_obj->type == OBJ_LIST)
    {
        list_free((list*)free_obj->value);
    }
    else
    {
        free(free_obj->value);
    }
    free(free_obj);
}