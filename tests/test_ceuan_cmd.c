#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "ceuan_cmd.h"
#include "dynamic_buffer.h"
#include "dict.h"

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
    dict* cmd_dict = ceuan_cmd_new();
    printf("main cmd_dict1: %zu\n", cmd_dict->table[0]->bucket_num);
    printf("初始化成功\n");

    args_count = 3;
    dynamic_buffer_write(args[0], "set", strlen("set"));
    dynamic_buffer_write(args[1], "abc", strlen("abc"));
    dynamic_buffer_write(args[2], "123", strlen("123"));
    printf("开始第一次设置\n");
    printf("main cmd_dict1: %zu\n", cmd_dict->table[0]->bucket_num);
    ceuan_cmd_dispatch(cmd_dict, db, args, args_count, &send_buf);
    dynamic_buffer_clear(send_buf);
    printf("第一段设置成功\n");

    args_count = 5;
    dynamic_buffer_write(args[0], "set", strlen("set"));
    dynamic_buffer_write(args[1], "abc", strlen("abc"));
    dynamic_buffer_write(args[2], "123", strlen("123"));
    dynamic_buffer_write(args[3], "xx", strlen("xx"));
    dynamic_buffer_write(args[4], "1500", strlen("1500"));
    ceuan_cmd_dispatch(cmd_dict, db, args, args_count, &send_buf);
    dynamic_buffer_clear(send_buf);

    sleep(1);

    args_count = 2;
    dynamic_buffer_write(args[0], "get", strlen("get"));
    dynamic_buffer_write(args[1], "abc", strlen("abc"));
    printf("开始获取数据\n");
    ceuan_cmd_dispatch(cmd_dict, db, args, args_count, &send_buf);
    printf("%.*s", (int)send_buf->len, send_buf->data);

    ceuan_cmd_free(cmd_dict);
    return 0;
}