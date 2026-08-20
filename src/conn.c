#include <stdlib.h>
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
int conn_free(void* c)
{
    if (c == NULL)
    {
        return 0;
    }
    conn* co = c;
    dynamic_buffer_free(co->recv_buf);
    dynamic_buffer_free(co->send_buf);
    free(co);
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

