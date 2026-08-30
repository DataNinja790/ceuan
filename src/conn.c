#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "conn.h"

/**
 * 实现说明: 创建conn结构体并初始化
 */
conn* conn_new(int fd)
{
    conn* c = malloc(sizeof(conn));
    if (c == NULL)
    {
        return NULL;
    }
    c->fd = fd;
    c->recv_buf = dynamic_buffer_new(NULL, 0);
    if (c->recv_buf == NULL)
    {
        free(c);
        return NULL;
    }
    c->send_buf = dynamic_buffer_new(NULL, 0);
    if (c->send_buf == NULL)
    {
        free(c->recv_buf);
        free(c);
        return NULL;
    }
    c->is_in_ready_msg_list = 0;
    return c;
}

/**
 * 实现说明: 判断两个conn的fd是否相同
 */
int conn_equal(void* c1, void* c2)
{
    if (c1 == NULL || c2 == NULL)
    {
        return 0;
    }
    conn* co1 = c1;
    conn* co2 = c2;
    return co1->fd == co2->fd;
}

/**
 * 实现说明: 直接调用dynamic_buffer_clear清空conn内部的缓冲区的内容，并把是否在任务链表设置为0
 */
int conn_clear(conn* c)
{
    if (c == NULL)
    {
        return 1;
    }
    c->is_in_ready_msg_list = 0;
    dynamic_buffer_clear(c->recv_buf);
    dynamic_buffer_clear(c->send_buf);
    return 0;
}

/**
 * 实现说明: 先释放conn内部成员的内存，再释放conn结构体的内存
 */
int conn_free(void* c)
{
    if (c == NULL)
    {
        return 0;
    }
    conn* co = c;
    dynamic_buffer_free(co->recv_buf);
    dynamic_buffer_free(co->send_buf);
    if (co->fd != -1)
    {
        close(co->fd);
    }
    free(co);
    return 0;
}