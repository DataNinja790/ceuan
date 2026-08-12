#include <stdio.h>
#include <stddef.h>
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    fixed_buffer* buf = fixed_buffer_new("123", sizeof("123"));
    size_t hash = fixed_buffer_hash(buf);
    printf("%zu\n", hash);
    hex_dump(buf->data, buf->len);
    fixed_buffer_free(buf);
    return 0;
}