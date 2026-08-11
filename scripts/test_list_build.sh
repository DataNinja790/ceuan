#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 build/list.o tests/test_list.c -o bin/test_list -I include