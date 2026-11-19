#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "ceuan_cmd.h"
#include "cmd_parse.h"
#include "ceuan_network.h"
#include "dynamic_buffer.h"
#include "ceuan_db.h"

static volatile int g_running = 1;

static void sigint_handler(int sig)
{
    (void)sig;
    g_running = 0;
    printf("\n收到Ctrl+C，准备退出并释放内存...\n");
}

int main(int argc, char* argv[])
{
    const char* listen_ip = "0.0.0.0";
    uint16_t listen_port = 23826;
    int opt;
    while ((opt = getopt(argc, argv, "h:p:")) != -1) {
        switch (opt) {
            case 'h':
                listen_ip = optarg;
                break;
            case 'p':
                listen_port = (uint16_t)atoi(optarg);
                break;
            default:
                fprintf(stderr, "用法: %s [-h 监听IP] [-p 监听端口]\n", argv[0]);
                return 1;
        }
    }
    // 注册ctrl+c时正常退出
    signal(SIGINT, sigint_handler);
    // 初始化网络
    ceuan_network_init((const char*)listen_ip, listen_port);
    // 初始化命令分发表
    ceuan_cmd_init();
    // 初始化数据库
    ceuan_db* db = ceuan_db_new(16);
    // 初始化命令解析缓存
    cmd_parse_pool_init(8);
    // 创建缓存
    dynamic_buffer* resp_packet = NULL;
    size_t resp_packet_len = 0;
    dynamic_buffer* send_buf = dynamic_buffer_new(NULL, 0);
    dynamic_buffer** args = NULL;
    size_t args_count = 0;
    printf("ceuan服务端启动成功\n");
    printf("监听IP: %s, 端口: %d\n", listen_ip, listen_port);
    // 开始主循环
    while (g_running)
    {
        // 获取RESP报文
        int fd = ceuan_network_wait_packet(&resp_packet, &resp_packet_len);
        if (fd != -1)
        {
            // 获取到了报文，解析成命令数组
            args = cmd_parse_parse(resp_packet->data, resp_packet_len, &args_count);
            // 将命令数组交给命令分发函数
            ceuan_cmd_dispatch(db, args, args_count, &send_buf);
            // 将结果写入到网络的写缓冲区
            ceuan_network_write(fd, send_buf);
            // 将当前报文从读缓冲区中清除
            dynamic_buffer_consume(resp_packet, resp_packet_len);
            // 清空send_buf
            dynamic_buffer_clear(send_buf);
        }
    }
    // 释放内存
    ceuan_network_free();
    ceuan_cmd_free();
    ceuan_db_free(db);
    cmd_parse_pool_free();
    dynamic_buffer_free(send_buf);
    return 0;
}