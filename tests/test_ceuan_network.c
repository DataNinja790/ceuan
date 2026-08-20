#include <stdio.h>
#include "ceuan_network.h"
#include "utils.h"
#include "res_utils.h"

int main()
{
    int ret = ceuan_network_init("0.0.0.0", 6394);
    if (ret != 0)
    {
        printf("网络初始化失败\n");
        return 1;
    }
    dynamic_buffer* resp_packet = NULL;
    size_t resp_packet_len = 0;
    dynamic_buffer* send_buf = dynamic_buffer_new(NULL, 0);
    res_write_simple_str(&send_buf, "OK");
    while (1)
    {
        int fd = ceuan_network_wait_packet(&resp_packet, &resp_packet_len);
        if (fd != -1)
        {
            ceuan_network_write(fd, send_buf);
            dynamic_buffer_consume(resp_packet, resp_packet_len);
        }
    }
    return 0;
}