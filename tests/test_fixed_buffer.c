#include <stdio.h>
#include <stddef.h>
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    fixed_buffer* buf1 = fixed_buffer_new("abc", sizeof("abc"));
    fixed_buffer* buf2 = fixed_buffer_new("1bc", sizeof("1bc"));
    printf("%d\n", fixed_buffer_equal_case_insensitive(buf1, buf2));
    fixed_buffer_free(buf1);
    fixed_buffer_free(buf2);
    return 0;
}