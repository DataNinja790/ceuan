#!/bin/bash
set -e
gcc -std=c99 -c src/list.c -o build/list.o -I include
gcc -g -Wall -Wextra -std=c99 build/list.o tests/test_list.c -o bin/test_list -I include