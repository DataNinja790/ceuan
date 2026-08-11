#include <stdio.h>
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    fixed_buffer* buf = fixed_buffer_new("123", sizeof("123"));
    hex_dump(buf->data, buf->len);
    fixed_buffer_free(buf);
    return 0;
}