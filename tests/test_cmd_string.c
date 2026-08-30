#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "cmd_string.h"
#include "dynamic_buffer.h"
#include "utils.h"

int main()
{
    dynamic_buffer** args = malloc(sizeof(dynamic_buffer*) * 10);
    size_t args_count = 2;
    for (int i = 0; i < 10; i++)
    {
        args[i] = dynamic_buffer_new(NULL, 0);
    }
    ceuan_db* db = ceuan_db_new((size_t)8);
    dynamic_buffer* send_buf = dynamic_buffer_new(NULL, 0);

    dynamic_buffer_write(args[0], "abc", strlen("abc"));
    dynamic_buffer_write(args[1], "123", strlen("123"));
    cmd_set(db, args, args_count, &send_buf);
    dynamic_buffer_clear(send_buf);

    // dynamic_buffer_write(args[1], "1234", strlen("1234"));
    // dynamic_buffer_write(args[2], "nx", strlen("nx"));
    // args_count = 3;
    // cmd_set(db, args, args_count, &send_buf);
    // dynamic_buffer_clear(send_buf);

    // dynamic_buffer_write(args[0], "123", strlen("123"));
    // dynamic_buffer_write(args[2], "xx", strlen("xx"));
    // cmd_set(db, args, args_count, &send_buf);
    // dynamic_buffer_clear(send_buf);

    args_count = 4;
    dynamic_buffer_write(args[0], "abc", strlen("abc"));
    dynamic_buffer_write(args[1], "123", strlen("123"));
    dynamic_buffer_write(args[2], "xx", strlen("xx"));
    dynamic_buffer_write(args[3], "1500", strlen("1500"));
    cmd_set(db, args, args_count, &send_buf);
    dynamic_buffer_clear(send_buf);

    sleep(1);

    args_count = 1;
    printf("开始获取数据\n");
    cmd_get(db, args, args_count, &send_buf);
    printf("%.*s", (int)send_buf->len, send_buf->data);

    return 0;
}