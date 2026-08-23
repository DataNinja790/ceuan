#include "dynamic_buffer.h"

typedef struct conn {
    int fd;
    dynamic_buffer* recv_buf;
    dynamic_buffer* send_buf;
    int is_in_ready_msg_list;
} conn;

conn* conn_new(int fd);

int conn_equal(void* c1, void* c2);

int conn_clear(conn* c);

int conn_free(void* c);