#include <stdio.h>
#include "dynamic_buffer.h"
#include "list.h"
#include "value_obj.h"

void printf_list(list* l)
{
    list_node* node = l->head;
    int count = 0;
    while (node != NULL)
    {
        dynamic_buffer* buf = (dynamic_buffer*)((value_obj*)node->value)->value;
        printf("%.*s ", (int)buf->len, buf->data);
        node = node->next;
        count++;
    }
    printf("遍历了%d次\n", count);
}

int main()
{
    char number[] = "123456789";
    list* buf_l0 = list_new(NULL, value_obj_free);
    for (int i = 0; i < 3; i++)
    {
        list_push_back(buf_l0, value_obj_new(dynamic_buffer_new(number + i, 1), OBJ_DYNAMIC_BUFFER));
    }
    list* buf_l1 = list_new(NULL, value_obj_free);
    for (int i = 0; i < 3; i++)
    {
        list_push_back(buf_l1, value_obj_new(dynamic_buffer_new(number + i + 3, 1), OBJ_DYNAMIC_BUFFER));
    }
    list* buf_l2 = list_new(NULL, value_obj_free);
    for (int i = 0; i < 3; i++)
    {
        list_push_back(buf_l2, value_obj_new(dynamic_buffer_new(number + i + 6, 1), OBJ_DYNAMIC_BUFFER));
    }
    list* list_l = list_new(NULL, value_obj_free);
    list_push_back(list_l, value_obj_new(buf_l0, OBJ_LIST));
    list_push_back(list_l, value_obj_new(buf_l1, OBJ_LIST));
    list_push_back(list_l, value_obj_new(buf_l2, OBJ_LIST));
    list_node* node = list_l->head;
    while (node != NULL)
    {
        printf_list(((value_obj*)node->value)->value);
        node = node->next;
    }
    list_free(list_l);
    return 0;
}