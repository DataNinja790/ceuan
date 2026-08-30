#include "dynamic_buffer.h"

/* 每一个fd的缓存结构体 */
typedef struct conn {
    /* 对应的fd */
    int fd;
    /* 读缓冲区 */
    dynamic_buffer* recv_buf;
    /* 写缓冲区 */
    dynamic_buffer* send_buf;
    /* 是否被加入到任务链表 */
    int is_in_ready_msg_list;
} conn;

/**
 * 创建缓存结构体并初始化
 * fd: 对应的fd
 * 返回值: fd的缓存结构体
 */
conn* conn_new(int fd);

/**
 * 比较两个conn是否一样，注意这里只要fd一样就是一样
 * c1: 值1
 * c2: 值2
 * 返回值: 相同返回1，不同返回0
 */
int conn_equal(void* c1, void* c2);

/**
 * 把conn中的读写缓冲区清空，并把is_in_ready_msg_list设置为0，但fd不会变
 * c: 需要处理的conn
 * 返回值: 成功返回0，失败返回1
 */
int conn_clear(conn* c);

/**
 * 释放conn结构体的内存
 * c: 需要释放的conn结构体指针
 * 返回值: 成功返回0，失败返回1
 */
int conn_free(void* c);