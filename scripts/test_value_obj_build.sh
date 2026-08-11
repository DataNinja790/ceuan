#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/utils.o build/list.o build/value_obj.o build/dynamic_buffer.o tests/test_value_obj.c -o bin/test_value_obj -I include