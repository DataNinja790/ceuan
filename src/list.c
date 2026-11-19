#include <stdio.h>
#include <stdlib.h>
#include "list.h"

/*
 * 实现说明: 创建一个新的链表，初始化头尾指针为NULL，长度为0，并设置数据比较和释放函数指针
 */
list* list_new(int (*value_match)(void* value, void* key), void (*value_free)(void* value))
{
    list* l = malloc(sizeof(list));
    if (!l)
    {
        return NULL;
    }
    l->head = NULL;
    l->tail = NULL;
    l->len = 0;
    l->value_match = value_match;
    l->value_free = value_free;
    return l;
}

/**
 * 实现说明: 直接判断链表长度是否为0
 */
int list_has_elements(const list* l)
{
    return l->len != 0;
}

/*
 * 实现说明: 创建一个新的节点，并初始化新节点，如果当前没有头节点则设置头节点和尾节点为当前的新节点，
 * 否则设置头节点的前一个节点为新节点，并将新节点的下一个节点设置为当前的头节点，最后更新链表
 * 的头节点为新节点，并增加链表长度
 */
void list_push_front(list* l, void* value)
{
    if (l == NULL || value == NULL)
    {
        return;
    }
    list_node* new_node = malloc(sizeof(list_node));
    if (new_node == NULL)
    {
        return;
    }
    new_node->value = value;
    new_node->prev = NULL;
    new_node->next = l->head;
    if (l->head != NULL)
    {
        l->head->prev = new_node;
    } 
    else
    {
        l->tail = new_node;
    }
    l->head = new_node;
    l->len++;
}

/*
 * 实现说明: 创建一个新的节点，并初始化新节点，如果当前没有尾节点则设置头节点和尾节点为当前的新节点，
 * 否则设置尾节点的下一个节点为新节点，并将新节点的前一个节点设置为当前的尾节点，
 * 最后更新链表的尾节点为新节点，并增加链表长度
 */
void list_push_back(list* l, void* value)
{
    if (l == NULL || value == NULL) 
    {
        return;
    }
    list_node* new_node = malloc(sizeof(list_node));
    if (new_node == NULL) 
    {
        return;
    }
    new_node->value = value;
    new_node->prev = l->tail;
    new_node->next = NULL;
    if (l->tail != NULL)
    {
        l->tail->next = new_node;
    } 
    else 
    {
        l->head = new_node;
    }
    l->tail = new_node;
    l->len++;
}

/**
 * 实现说明: 从头部删除元素（如果链表为空直接返回，不操作）
 */
void list_delete_front(list* l)
{
    if (l == NULL || l->len == 0)
    {
        return;
    }
    list_node* delete_list_node = l->head;
    l->head = l->head->next;
    if (l->len == 1)
    {
        l->tail = NULL;
    }
    if (l->value_free != NULL)
    {
        l->value_free(delete_list_node->value);
    }
    free(delete_list_node);
    l->len--;
}

/**
 * 实现说明: 从尾部删除元素（如果链表我空直接返回，不操作）
 */
void list_delete_back(list* l)
{
    if (l == NULL || l->len == 0)
    {
        return;
    }
    list_node* delete_list_node = l->tail;
    l->tail = l->tail->prev;
    if (l->len == 1)
    {
        l->head = NULL;
    }
    if (l->value_free != NULL)
    {
        l->value_free(delete_list_node->value);
    }
    free(delete_list_node);
    l->len--;
}

/*
 * 实现说明: 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 删除第一个匹配的元素，并释放该元素的内存空间
 */
void list_delete_match(list* l, void* key)
{
    if (l == NULL || l->value_match == NULL || key == NULL)
    {
        return;
    }
    list_node* current = l->head;
    while (current != NULL)
    {
        if (l->value_match(current->value, key)) {
            if (current->prev != NULL)
            {
                current->prev->next = current->next;
            } 
            else
            {
                l->head = current->next;
            }
            if (current->next != NULL)
            {
                current->next->prev = current->prev;
            } 
            else
            {
                l->tail = current->prev;
            }
            if (l->value_free != NULL)
            {
                l->value_free(current->value);
            }
            free(current);
            l->len--;
            return;
        }
        current = current->next;
    }
}

/**
 * 实现说明: 从头部获取元素（如果链表为空，直接返回NULL）
 */
void* list_get_front(const list* l)
{
    if (l->len == 0)
    {
        return NULL;
    }
    return l->head->value;
}

/**
 * 实现说明: 从尾部获取元素（如果链表为空，直接返回NULL）
 */
void* list_get_back(const list* l)
{
    if (l->len == 0)
    {
        return NULL;
    }
    return l->tail->value;
}

/*
 * 实现说明: 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 返回第一个匹配的元素的值指针，如果没有匹配的元素则返回NULL
 */
void* list_get_match(list* l, void* key)
{
    if (l == NULL || l->value_match == NULL || key == NULL)
    {
        return NULL;
    }
    list_node* current = l->head;
    while (current != NULL)
    {
        if (l->value_match(current->value, key))
        {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

/**
 * 实现说明: 设置链表头部的元素为新的元素
 */
void list_set_frone(list* l, void* new_value)
{
    if (l == NULL || l->len == 0)
    {
        return;
    }
    if (l->head->value != NULL)
    {
        l->value_free(l->head->value);
    }
    l->head->value = new_value;
}

/**
 * 实现说明: 设置链表尾部的元素为新的元素
 */
void list_set_back(list* l, void* new_value)
{
    if (l == NULL || l->len == 0)
    {
        return;
    }
    if (l->tail->value != NULL)
    {
        l->value_free(l->tail->value);
    }
    l->tail->value = new_value;
}

/*
 * 实现说明: 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 如果匹配则将该元素的值指针更新为new_value，并释放原有的值指针所指向的内
 * 存空间，如果没有匹配的元素则不做任何操作
 */
void list_set_match(list* l, void* new_value, void* key) {
    if (l == NULL || l->value_match == NULL || key == NULL) {
        return;
    }
    list_node* current = l->head;
    while (current != NULL) {
        if (l->value_match(current->value, key)) {
            if (l->value_free != NULL) {
                l->value_free(current->value);
            }
            current->value = new_value;
            return;
        }
        current = current->next;
    }
}

/*
 * 实现说明: 从链表头开始依次释放节点中的数据，并释放节点，最后释放链表结构体本身
 */
void list_free(list* l)
{
    if (l == NULL)
    {
        return;
    }
    list_node* current = l->head;
    while (current != NULL)
    {
        list_node* next = current->next;
        if (l->value_free)
        {
            l->value_free(current->value);
        }
        free(current);
        current = next;
    }
    free(l);
}