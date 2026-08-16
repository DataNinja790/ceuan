#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "fixed_buffer.h"
#include "value_obj.h"
#include "dynamic_buffer.h"
#include "ceuan_db.h"

int main()
{
    ceuan_db* db = ceuan_db_new(4);
    if (db == NULL)
    {
        return 1;
    }
    fixed_buffer* set_key = fixed_buffer_new("abc", strlen("abc"));
    value_obj* set_value = value_obj_new(dynamic_buffer_new("123", sizeof("123")), OBJ_DYNAMIC_BUFFER);
    ceuan_db_set_ex(db, set_key, set_value, 0, 0, 1000);
    fixed_buffer* get_key = fixed_buffer_new("abc", strlen("abc"));
    value_obj* get_value = NULL;
    get_value = ceuan_db_get(db, get_key);
    if (get_value != NULL)
    {
        dynamic_buffer* get_buf = (dynamic_buffer*)get_value->value;
        printf("%s\n", get_buf->data);
    }
    sleep(1);
    get_value = ceuan_db_get(db, get_key);
    if (get_value == NULL)
    {
        printf("get_value is NULL\n");
    }
    if (!ceuan_db_exists(db, get_key))
    {
        printf("get_value is no\n");
    }
    return 0;
}