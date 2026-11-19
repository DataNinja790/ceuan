#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include "dynamic_array.h"
#include "dynamic_buffer.h"
#include "ceuan_network.h"
#include "list.h"
#include "conn.h"
#include "res_utils.h"
#include "utils.h"

/* 网络结构体 */
typedef struct network
{
    /* epoll返回就绪fd时使用的数组 */
    struct epoll_event event_arr[1024];
    /* epoll返回就绪fd时使用的数组的长度 */
    size_t event_arr_len;
    /* 存放conn的动态数组，fd就是下标 */
    dynamic_array* conns;
    /* 存放有完整报文的conn的链表 */
    list* ready_msg_conn_list;
    /* 连接的fd */
    int listen_fd;
    /* epoll的fd */
    int epfd;
} network;

/* 网络结构体实例 */
static network net = { 0 };

/**
 * 实现说明: 设置对应的fd为非阻塞
 */
static int set_nonblock(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1)
    {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

/**
 * 实现说明: 先从任务队列中删除fd的任务，再从epoll中删除对应的fd，并关闭fd
 */
static int socket_close(int fd)
{
    if (fd < 0)
    {
        return 1;
    }
    conn* fd_conn = dynamic_array_get(net.conns, (size_t)fd);
    if (fd_conn != NULL)
    {
        fd_conn->fd = -1;
    }
    list_delete_match(net.ready_msg_conn_list, dynamic_array_get(net.conns, (size_t)fd));
    epoll_ctl(net.epfd, EPOLL_CTL_DEL, fd, NULL);
    close(fd);
    return 0;
}

/**
 * 实现说明: 循环建立连接
 */
static int socket_accept(void)
{
    while (1)
    {
        int fd = accept(net.listen_fd, NULL, NULL);
        if (fd < 0)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
            {
                break;
            }
            return 1;
        }
        conn* fd_conn = dynamic_array_get(net.conns, (size_t)fd);
        if (fd_conn == NULL)
        {
            conn* c = conn_new(fd);
            if (c == NULL)
            {
                socket_close(fd);
                return 1;
            }
            dynamic_array_set(net.conns, (size_t)fd, c);
        }
        else
        {
            fd_conn->fd = fd;
            conn_clear(fd_conn);
        }
        struct epoll_event event = { 0 };
        event.data.fd = fd;
        event.events = EPOLLIN;
        epoll_ctl(net.epfd, EPOLL_CTL_ADD, fd, &event);
        set_nonblock(fd);
    }
    return 0;
}

/**
 * 实现说明: 从缓冲区中读取数据到对应的conn中
 */
static int handle_read(int fd)
{
    if (fd < 0)
    {
        return 1;
    }
    conn* fd_conn = dynamic_array_get(net.conns, (size_t)fd);
    if (fd_conn == NULL)
    {
        return 1;
    }
    char temp[16384] = { 0 };
    const ssize_t n = recv(fd, temp, 4096, 0);
    if (n == 0)
    {
        socket_close(fd);
        return 1;
    }
    else if (n < 0)
    {
        if(errno == EAGAIN || errno == EWOULDBLOCK)
        {
            return 0;
        }
        socket_close(fd);
        return 1;
    }
    dynamic_buffer* buf = dynamic_buffer_append(fd_conn->recv_buf, temp, (size_t)n);
    if (buf == NULL)
    {
        return 1;
    }
    fd_conn->recv_buf = buf;
    if (fd_conn->is_in_ready_msg_list)
    {
        return 0;
    }
    size_t resp_packet_len = resp_get_full_len(fd_conn->recv_buf);
    if (resp_packet_len > 0)
    {
        list_push_back(net.ready_msg_conn_list, fd_conn);
        fd_conn->is_in_ready_msg_list = 1;
    }
    return 0;
}

/**
 * 实现说明: 从conn写入数据到内核缓冲区中
 */
static int handle_write(int fd)
{
    if (fd < 0)
    {
        return 1;
    }
    conn* fd_conn = dynamic_array_get(net.conns, (size_t)fd);
    if (fd_conn == NULL)
    {
        return 1;
    }
    const ssize_t n = send(fd, fd_conn->send_buf->data, fd_conn->send_buf->len, MSG_NOSIGNAL);
    if (n == 0 && fd_conn->send_buf->len > 0)
    {
        socket_close(fd);
        return 1;
    }
    if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)
    {
        socket_close(fd);
        return 1;
    }
    dynamic_buffer_consume(fd_conn->send_buf, (size_t)n);
    // 只有当send_buf中没有数据时才移除写事件（不需要添加写事件，因为进入这个方法说明当前fd已经监听了写事件）
    if (fd_conn->send_buf->len == 0)
    {
        struct epoll_event event = { 0 };
        event.data.fd = fd;
        event.events = EPOLLIN;
        epoll_ctl(net.epfd, EPOLL_CTL_MOD, fd, &event);
    }
    return 0;
}

/**
 * 实现说明: 建立监听，并初始化缓存
 */
int ceuan_network_init(const char* ip, uint16_t port)
{
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        return 1;
    }
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    int ret = bind(listen_fd, (struct sockaddr*)&addr, sizeof(addr));
    if (ret == -1)
    {
        perror("bind failed");
        close(listen_fd);
        return 1;
    }
    ret = listen(listen_fd, SOMAXCONN);
    if (ret == -1)
    {
        perror("bind failed");
        close(listen_fd);
        return 1;
    }
    int epfd = epoll_create(1);
    if (epfd == -1)
    {
        perror("epoll_create1 fail");
        close(listen_fd);
        return 1;
    }
    struct epoll_event event = { 0 };
    event.data.fd = listen_fd;
    event.events = EPOLLIN;
    ret = epoll_ctl(epfd, EPOLL_CTL_ADD, listen_fd, &event);
    if (ret == -1)
    {
        perror("epoll_ctl add listen_fd");
        close(listen_fd);
        return 1;
    }
    net.conns = dynamic_array_new(8, conn_free);
    if (net.conns == NULL)
    {
        perror("epoll_ctl add listen_fd");
        close(listen_fd);
        return 1;
    }
    net.ready_msg_conn_list = list_new(conn_equal, NULL);
    if (net.ready_msg_conn_list == NULL)
    {
        dynamic_array_free(net.conns);
        close(listen_fd);
        return 1;
    }
    net.epfd = epfd;
    net.listen_fd = listen_fd;
    net.event_arr_len = 1024;
    set_nonblock(listen_fd);
    return 0;
}

/**
 * 实现说明: 如果任务链表有任务，则直接解析任务链表中报文并返回，如果没有，则处理epoll的通知
 */
int ceuan_network_wait_packet(dynamic_buffer** buf, size_t* len)
{
    while (list_has_elements(net.ready_msg_conn_list))
    {
        conn* fd_conn = list_get_front(net.ready_msg_conn_list);
        size_t resp_packet_len = resp_get_full_len(fd_conn->recv_buf);
        if (resp_packet_len == 0)
        {
            fd_conn->is_in_ready_msg_list = 0;
            list_delete_front(net.ready_msg_conn_list);
            continue;
        }
        *len = resp_packet_len;
        *buf = fd_conn->recv_buf;
        return fd_conn->fd;
    }
    int event_count = epoll_wait(net.epfd, net.event_arr, (int)net.event_arr_len, -1);
    for (int i = 0; i < event_count; i++)
    {
        struct epoll_event event = net.event_arr[i];
        if (event.data.fd == net.listen_fd)
        {
            socket_accept();
        }
        else
        {
            if (event.events & EPOLLIN)
            {
                handle_read(event.data.fd);
            }
            if (event.events & EPOLLOUT)
            {
                handle_write(event.data.fd);
            }
            if ((event.events & EPOLLHUP) || (event.events & EPOLLERR))
            {
                socket_close(event.data.fd);
            }
        }
    }
    return -1;
}

/**
 * 实现说明: 写入数据到指定fd的conn中，如果再写入前conn是空的则要设置epoll监听这个fd的写事件
 */
int ceuan_network_write(int fd, const dynamic_buffer* buf)
{
    if (fd < 0 || buf == NULL)
    {
        return 1;
    }
    conn* fd_conn = dynamic_array_get(net.conns, (size_t)fd);
    if (fd_conn == NULL)
    {
        return 1;
    }
    size_t old_len = fd_conn->send_buf->len;
    dynamic_buffer* new_send_buf = dynamic_buffer_append(fd_conn->send_buf, buf->data, buf->len);
    if (new_send_buf == NULL)
    {
        return 1;
    }
    fd_conn->send_buf = new_send_buf;
    if (old_len == 0)
    {
        struct epoll_event event = { 0 };
        event.data.fd = fd;
        event.events = EPOLLIN | EPOLLOUT;
        epoll_ctl(net.epfd, EPOLL_CTL_MOD, fd, &event);
    }
    return 0;
}

/**
 * 实现说明: 断开连接，并释放缓存
 */
int ceuan_network_free(void)
{
    list_free(net.ready_msg_conn_list);
    dynamic_array_free(net.conns);
    return 0;
}