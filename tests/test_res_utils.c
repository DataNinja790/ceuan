#include <stdio.h>
#include "res_utils.h"
#include "utils.h"
#include "dynamic_buffer.h"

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
    return 0;
}