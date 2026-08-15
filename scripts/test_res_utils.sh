#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 -I include \
    tests/test_res_utils.c \
    build/*.o \
    -o bin/test_res_utils