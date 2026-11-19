#ifndef LIST_H
#define LIST_H

#include <stddef.h>

/* 节点结构体 */
typedef struct list_node {
    void* value;                /* 数据指针 */
    struct list_node* prev;     /* 指向前一个节点的指针 */
    struct list_node* next;     /* 指向后一个节点的指针 */
} list_node;

/* 链表结构体 */
typedef struct list {
    /* 指向链表头节点的指针 */
    list_node* head;  
    /* 指向链表尾节点的指针 */                                  
    list_node* tail;           
    /* 链表长度 */                         
    size_t len;
    /* 数据匹配函数指针，用于判断链表中的数据是否和传入的key匹配
     * value: 链表中的数据指针
     * key: 用于匹配的关键字指针
     * 返回值: 匹配返回非零值，不匹配返回0
     */     
    int (*value_match)(void* value, void* key);
    /* 数据释放函数指针
     * value: 链表中的数据指针
     * 无返回值
     */     
    void (*value_free)(void* value);     
} list;

/*
 * 创建链表
 * value_match: 数据比较函数指针，用于判断两个数据是否相等
 * value_free: 数据释放函数指针，用于释放链表中存储的数据
 * 返回值: 成功返回创建的链表指针，失败返回NULL
 */
list* list_new(int (*value_match)(void* value, void* key), void (*value_free)(void* value));

/**
 * 判断链表是否有元素
 * l: 需要判断的链表
 * 返回值: 如果有元素返回1，没有返回0
 */
int list_has_elements(const list* l);

/*
 * 从头部插入元素
 * l: 要插入的链表（传入NULL时直接返回，不操作）
 * value: 要插入的数据（一定要确保和传入函数指针匹配的类型，传入NULL时直接返回，不操作）
 * 无返回值
 */
void list_push_front(list* l, void* value);

/*
 * 从尾部插入元素
 * l: 要插入的链表（传入NULL时直接返回，不操作）
 * value: 要插入的数据（一定要确保和传入函数指针匹配的类型，传入NULL时直接返回，不操作）
 * 无返回值
 */
void list_push_back(list* l, void* value);

/**
 * 从头部删除元素（如果链表为空直接返回，不操作）
 * l: 要删除的链表（传入NULL时直接返回，不操作）
 */
void list_delete_front(list* l);

/**
 * 从尾部删除元素（如果链表我空直接返回，不操作）
 * l: 要删除的链表（传入NULL时直接返回，不操作）
 */
void list_delete_back(list* l);

/*
 * 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 删除第一个匹配的元素，并释放该元素的内存空间
 * l: 要删除元素的链表（传入NULL时直接返回，不操作）
 * key: 用于匹配的关键字（一定要确保和传入函数指针匹配的类型，传入NULL时直接返回，不操作）
 * 无返回值
 */
void list_delete_match(list* l, void* key);

/**
 * 从头部获取元素（如果链表为空，直接返回NULL）
 * l: 要查找元素的链表（传入NULL时直接返回NULL）
 */
void* list_get_front(const list* l);

/**
 * 从尾部获取元素（如果链表为空，直接返回NULL）
 * l: 要查找元素的链表（传入NULL时直接返回NULL）
 */
void* list_get_back(const list* l);

/*
 * 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 返回第一个匹配的元素的值指针，如果没有匹配的元素则返回NULL
 * l: 要查找元素的链表（传入NULL时直接返回NULL）
 * key: 用于匹配的关键字（一定要确保和传入函数指针匹配的类型，传入NULL时直接返回，不操作）
 * 返回值: 匹配的元素的值指针，没有匹配的元素则返回NULL（这个返回的一定不要free，返回的就是内部的指针）
 */
void* list_get_match(list* l, void* key);

/**
 * 设置链表头部的元素为新的元素
 * l: 要修改元素的链表（传入NULL时直接返回，不操作）
 * new_value: 新的值指针（一定要确保和传入函数指针匹配的类型，传入NULL时存储NULL）
 * 无返回值
 */
void list_set_frone(list* l, void* new_value);

/**
 * 设置链表尾部的元素为新的元素
 * l: 要修改元素的链表（传入NULL时直接返回，不操作）
 * new_value: 新的值指针（一定要确保和传入函数指针匹配的类型，传入NULL时存储NULL）
 * 无返回值
 */
void list_set_back(list* l, void* new_value);

/*
 * 根据传入的value_match函数来依次判断链表中的元素是否和key匹配，
 * 如果匹配则将该元素的值指针替换为新的值指针
 * l: 要修改元素的链表（传入NULL时直接返回，不操作）
 * new_value: 新的值指针（一定要确保和传入函数指针匹配的类型，传入NULL时存储NULL）
 * key: 用于匹配的关键字（一定要确保和传入函数指针匹配的类型，传入NULL时直接返回，不操作）
 * 无返回值
 */
void list_set_match(list* l, void* new_value, void* key);

/*
 * 销毁链表
 * l: 需要销毁的链表指针（传入NULL时无操作，直接返回）
 * 无返回值
 */
void list_free(list* l);

#endif