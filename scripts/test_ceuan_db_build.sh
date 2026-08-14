#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 \
    -I include \
    tests/test_ceuan_db.c \
    build/*.o \
    -o bin/test_ceuan_db