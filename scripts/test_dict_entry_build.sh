#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/dynamic_buffer.o build/dict_entry.o tests/test_dict_entry.c -o bin/test_dict_entry -I include