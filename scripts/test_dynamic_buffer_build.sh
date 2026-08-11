#!/bin/bash
set -e
gcc -std=c99 -c src/dynamic_buffer.c -o build/dynamic_buffer.o -I include
gcc -g -Wall -Wextra -std=c99 build/dynamic_buffer.o build/utils.o tests/test_dynamic_buffer.c -o bin/test_dynamic_buffer -I include