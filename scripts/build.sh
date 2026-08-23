#!/bin/bash
set -e
filename=$1
gcc -g -Wall -Wextra -std=c99 -o2 -I include \
    tests/${filename}.c \
    build/*.o \
    -o bin/${filename}
bin/${filename}