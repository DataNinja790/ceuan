#!/bin/bash
set -e
scripts/module_build.sh
filename=main
gcc -g -Wall -Wextra -Wpedantic -Wshadow -std=c99 -O2 -I include \
    src/${filename}.c \
    build/*.o \
    -o bin/ceuan-server
bin/ceuan-server