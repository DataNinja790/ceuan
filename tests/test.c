#include <stdio.h>
#include "dynamic_buffer.h"
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    char name[] = "dynamic_buffer12";
    dynamic_buffer* dyn_buf = dynamic_buffer_new(name, sizeof(name));
    printf("%.*s, %zu, %zu\n", (int)dyn_buf->len, dyn_buf->data, dyn_buf->len, sizeof(name));
    fixed_buffer* fix_buf = (fixed_buffer*)((char*)dyn_buf + sizeof(dynamic_buffer) - sizeof(fixed_buffer));
    printf("%.*s, %zu, %zu\n", (int)fix_buf->len, fix_buf->data, fix_buf->len, sizeof(name));
    return 0;
}