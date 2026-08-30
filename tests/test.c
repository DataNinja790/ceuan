#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "dynamic_buffer.h"
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    char p[] = "a*aa";
    char s[] = "a1123aa";
    printf("%d\n", util_glob_match(p, strlen(p), s, strlen(s)));
    int* p1 = malloc(sizeof(int));
    printf("123\n");
    return 0;
}