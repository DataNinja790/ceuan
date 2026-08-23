#!/bin/bash
set -e

# 公共编译参数，全部文件共用
CFLAGS="-g -D_POSIX_C_SOURCE=200112L -std=c99 -O2 -I include"

gcc $CFLAGS -c src/dict_entry.c -o build/dict_entry.o
gcc $CFLAGS -c src/dict_table.c -o build/dict_table.o
gcc $CFLAGS -c src/dynamic_buffer.c -o build/dynamic_buffer.o
gcc $CFLAGS -c src/list.c -o build/list.o
gcc $CFLAGS -c src/utils.c -o build/utils.o
gcc $CFLAGS -c src/value_obj.c -o build/value_obj.o
gcc $CFLAGS -c src/fixed_buffer.c -o build/fixed_buffer.o
gcc $CFLAGS -c src/dict.c -o build/dict.o
gcc $CFLAGS -c src/ceuan_db.c -o build/ceuan_db.o
gcc $CFLAGS -c src/res_utils.c -o build/res_utils.o
gcc $CFLAGS -c src/cmd_string.c -o build/cmd_string.o
gcc $CFLAGS -c src/ceuan_cmd.c -o build/ceuan_cmd.o
gcc $CFLAGS -c src/cmd_parse.c -o build/cmd_parse.o
gcc $CFLAGS -c src/dynamic_array.c -o build/dynamic_array.o
gcc $CFLAGS -c src/ceuan_network.c -o build/ceuan_network.o
gcc $CFLAGS -c src/conn.c -o build/conn.o
gcc $CFLAGS -c src/cmd_generic.c -o build/cmd_generic.o