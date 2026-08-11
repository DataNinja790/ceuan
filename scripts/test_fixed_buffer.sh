#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/fixed_buffer.o build/utils.o tests/test_fixed_buffer.c -o bin/test_fixed_buffer -I include