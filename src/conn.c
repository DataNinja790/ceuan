#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "conn.h"

/**
 * 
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
 * 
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
 * 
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
 * 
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
    close(co->fd);
    free(co);
    return 0;
}