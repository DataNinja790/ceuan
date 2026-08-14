#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 -I include \
    tests/test_dict_table.c \
    build/*.o \
    -o bin/test_dict_table