#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "cmd_parse.h"
#include "utils.h"
#include "ceuan_db.h"
#include "dict.h"
#include "ceuan_cmd.h"

int main()
{
    int init = cmd_parse_pool_init(8);
    ceuan_db* db = ceuan_db_new((size_t)8);
    dynamic_buffer* send_buf = dynamic_buffer_new(NULL, 0);
    dict* cmd_dict = ceuan_cmd_new();
    if (init || db == NULL || send_buf == NULL || cmd_dict == NULL)
    {
        printf("初始化失败\n");
        return 1;
    }
    char packet[] = "*6\r\n$3\r\nset\r\n$3\r\nkey\r\n$3\r\nval\r\n$2\r\nxx\r\n$2\r\npx\r\n$4\r\n2000\r\n";
    dynamic_buffer* packet_buf = dynamic_buffer_new(packet, strlen(packet));
    size_t args_count = 0;
    dynamic_buffer** args = cmd_parse_parse(packet_buf, &args_count);
    for (size_t i = 0; i < args_count; i++)
    {
        util_hex_dump(args[i]->data, args[i]->len);
    }
    ceuan_cmd_dispatch(cmd_dict, db, args, args_count, &send_buf);

    sleep(1);

    char get_packet[] = "*2\r\n$3\r\nget\r\n$3\r\nkey\r\n";
    dynamic_buffer* get_packet_buf = dynamic_buffer_new(get_packet, strlen(get_packet));
    args_count = 0;
    args = cmd_parse_parse(get_packet_buf, &args_count);
    ceuan_cmd_dispatch(cmd_dict, db, args, args_count, &send_buf);
    printf("%.*s", (int)send_buf->len, send_buf->data);

    cmd_parse_pool_free();
    ceuan_db_free(db);
    dynamic_buffer_free(send_buf);
    dict_free(cmd_dict);
    return 0;
}