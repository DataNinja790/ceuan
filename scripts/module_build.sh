#!/bin/bash
set -e
gcc -std=c99 -c src/dict_entry.c -o build/dict_entry.o -I include
gcc -std=c99 -c src/dict_table.c -o build/dict_table.o -I include
gcc -std=c99 -c src/dynamic_buffer.c -o build/dynamic_buffer.o -I include
gcc -std=c99 -c src/list.c -o build/list.o -I include
gcc -std=c99 -c src/utils.c -o build/utils.o -I include
gcc -std=c99 -c src/value_obj.c -o build/value_obj.o -I include
gcc -std=c99 -c src/fixed_buffer.c -o build/fixed_buffer.o -I include
gcc -std=c99 -c src/dict.c -o build/dict.o -I include