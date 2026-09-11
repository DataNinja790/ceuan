#include <stdio.h>
#include "dict_table.h"
#include "dynamic_buffer.h"
#include "fixed_buffer.h"
#include "list.h"
#include "value_obj.h"
#include "utils.h"

int key_equal(void* key1, void* key2)
{
    return fixed_buffer_equal(key1,key2);
}

size_t key_hash(void* key)
{
    return fixed_buffer_hash(key);
}

void key_free(void* key)
{
    return fixed_buffer_free(key);
}

int main()
{
    
    return 0;
}