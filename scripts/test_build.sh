#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 -I include \
    tests/test.c \
    build/*.o \
    -o bin/test