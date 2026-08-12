#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/dynamic_buffer.o build/fixed_buffer.o build/list.h build/dict_table.o tests/test_dict_table.c -o bin/test_dict_entry -I include