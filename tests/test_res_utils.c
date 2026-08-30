#include <stdio.h>
#include <string.h>
#include "res_utils.h"
#include "utils.h"
#include "dynamic_buffer.h"
#include "fixed_buffer.h"

int main()
{
    dynamic_buffer* send_buf = dynamic_buffer_new(NULL, 0);

    res_write_simple_str(&send_buf, "OK");
    printf("simple_str: ");
    util_hex_dump(send_buf->data, send_buf->len);
    dynamic_buffer_clear(send_buf);

    res_write_error(&send_buf, "error");
    printf("error: ");
    util_hex_dump(send_buf->data, send_buf->len);
    dynamic_buffer_clear(send_buf);

    res_write_integer(&send_buf, 345162, 0);
    printf("+num: ");
    util_hex_dump(send_buf->data, send_buf->len);
    dynamic_buffer_clear(send_buf);

    res_write_integer(&send_buf, 13515, 1);
    printf("-num: ");
    util_hex_dump(send_buf->data, send_buf->len);
    dynamic_buffer_clear(send_buf);

    res_write_bulk_str(&send_buf, "\0\0\0\0\0", sizeof("\0\0\0\0\0"));
    printf("bulk_str: ");
    util_hex_dump(send_buf->data, send_buf->len);
    dynamic_buffer_clear(send_buf);

    char resp_packet[] = "*2\r\n$3\r\nget\r\n$3\r\nkey\r\n*123";
    dynamic_buffer* buf = dynamic_buffer_new(resp_packet, strlen(resp_packet));
    size_t resp_packet_len = resp_get_full_len(buf);
    printf("%zu\n", resp_packet_len);
    if (strlen(resp_packet) - 4 == resp_packet_len)
    {
        printf("成功！\n");
    }

    dynamic_buffer_clear(send_buf);
    size_t fix_arr_count = 2;
    fixed_buffer** fix_arr = malloc(sizeof(fixed_buffer*) * fix_arr_count);
    for (size_t i = 0; i < fix_arr_count; i++)
    {
        fix_arr[i] = fixed_buffer_new("123", strlen("123"));
    }
    res_write_arr(&send_buf, NULL, fix_arr_count);
    util_hex_dump(send_buf->data, send_buf->len);
    return 0;
}