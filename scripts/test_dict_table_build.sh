#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/dynamic_buffer.o build/dict_entry.o build/utils.o build/dict_table.o build/list.o build/fixed_buffer.o tests/test_dict_table.c -o bin/test_dict_table -I include