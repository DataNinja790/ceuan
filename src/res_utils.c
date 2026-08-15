#include <string.h>
#include <stdint.h>
#include "dynamic_buffer.h"

/**
 * 实现说明: 依次往send_buf填充"+"，str，"\r\n"
 */
void res_write_simple_str(dynamic_buffer** send_buf, const char* str)
{
    if (send_buf == NULL || *send_buf == NULL || str == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "+", strlen("+"));
    *send_buf = dynamic_buffer_append(*send_buf, str, strlen(str));
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/**
 * 实现说明: 依次往send_buf填充"-"，error_str，"\r\n"
 */
void res_write_error(dynamic_buffer** send_buf, const char* error_str)
{
    if (send_buf == NULL || *send_buf == NULL || error_str == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "-", strlen("-"));
    *send_buf = dynamic_buffer_append(*send_buf, error_str, strlen(error_str));
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/**
 * 实现说明: 依次往send_buf填充":"，num，"\r\n"
 */
void res_write_integer(dynamic_buffer** send_buf, uint64_t num, int is_negative)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, ":", strlen(":"));
    if (is_negative)
    {
        *send_buf = dynamic_buffer_append(*send_buf, "-", strlen("-"));
    }
    *send_buf = dynamic_buffer_append_u64_str(*send_buf, num);
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}

/** 
 * 实现说明: 如果data是NULL则依次往send_buf填充"$"，"-1"，"\r\n"，否则依次往send_buf填充"$"，len，"\r\n"，data，"\r\n"
 */
void res_write_bulk_str(dynamic_buffer** send_buf, const void* data, size_t len)
{
    if (send_buf == NULL || *send_buf == NULL)
    {
        return;
    }
    *send_buf = dynamic_buffer_append(*send_buf, "$", strlen("$"));
    if (data == NULL)
    {
        *send_buf = dynamic_buffer_append(*send_buf, "-1", strlen("-1"));
    }
    else
    {
        *send_buf = dynamic_buffer_append_u64_str(*send_buf, (uint64_t)len);
        *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
        *send_buf = dynamic_buffer_append(*send_buf, data, len);
    }
    *send_buf = dynamic_buffer_append(*send_buf, "\r\n", strlen("\r\n"));
}