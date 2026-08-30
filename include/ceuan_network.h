#ifndef CEUAN_NETWORK_H
#define CEUAN_NETWORK_H

#include "dynamic_buffer.h"

/**
 * 初始化网络，并初始化网络缓存
 * ip: 需要监听的ip
 * port: 程序绑定的端口
 * 返回值: 成功返回0，失败返回1
 */
int ceuan_network_init(const char* ip, uint16_t port);

/**
 * 阻塞并等待一份完整的报文，内部会自动建立连接和epoll事件处理
 * buf: 传出参数，会覆盖buf中的数据
 * len: 报文的长度
 * 返回值: 有报文返回报文对应的fd，没有返回-1
 */
int ceuan_network_wait_packet(dynamic_buffer** buf, size_t* len);

/**
 * 写入数据到对应fd的写缓冲区中，不会调用send，是写入自己维护的一个缓冲区
 * fd: 需要写入的fd
 * buf: 需要发送的报文
 * 返回值: 成功返回0，失败返回1
 */
int ceuan_network_write(int fd, const dynamic_buffer* buf);

/**
 * 释放网络资源，并关闭连接
 * 无参数
 * 返回值: 成功返回0，失败返回1
 */
int ceuan_network_free(void);

#endif