#ifndef CEUAN_NETWORK_H
#define CEUAN_NETWORK_H

#include "dynamic_buffer.h"

/**
 * 
 */
int ceuan_network_init(const char* ip, uint64_t port);

/**
 * 
 */
int ceuan_network_wait_packet(dynamic_buffer** buf, size_t* len);

/**
 * 
 */
int ceuan_network_write(int fd, const dynamic_buffer* buf);

/**
 * 
 */
int ceuan_network_free(void);

#endif