#!/bin/bash
set -e
gcc -g -Wall -Wextra -std=c99 tests/test_environment.c -o bin/test_environment