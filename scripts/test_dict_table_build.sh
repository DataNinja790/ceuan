#!/bin/bash
gcc -g -Wall -Wextra -std=c99 \
    -I include \
    tests/test_dict_table.c \
    build/value_obj.o \
    build/dynamic_buffer.o \
    build/dict_entry.o \
    build/utils.o \
    build/dict_table.o \
    build/list.o \
    build/fixed_buffer.o \
    -o bin/test_dict_table