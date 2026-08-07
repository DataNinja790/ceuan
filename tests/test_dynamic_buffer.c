#include <stdio.h>
#include "dynamic_buffer.h"

int main() {
    /* 正常创建 */
    printf("测试正常创建\n");
    char data[] = "Hello, World!";
    printf("初始buf数据: %s, 预期len: %zu\n", data, sizeof(data));
    dynamic_buffer* buf = dynamic_buffer_new(data, sizeof(data));
    printf("创建的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    printf("\n");

    /* 修改创建好的buf，新的数据大小刚好等于cap */
    printf("测试修改创建好的buf，新的数据大小刚好等于cap\n");
    char data1[] = "123456789123456";
    printf("修改buf数据: %s, 预期len: %zu\n", data1, sizeof(data1));
    buf = dynamic_buffer_write(buf, data1, sizeof(data1));
    printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    printf("\n");

    /* 修改创建好的buf，新的数据大小刚好大于cap */
    printf("测试修改创建好的buf，新的数据大小刚好大于cap\n");
    char data2[] = "1234567891234567";
    printf("修改buf数据: %s, 预期len: %zu\n", data2, sizeof(data2));
    buf = dynamic_buffer_write(buf, data2, sizeof(data2));
    printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    printf("\n");

    /* 测试写入数据的指针为NULL */
    printf("测试写入数据的指针为NULL\n");
    buf = dynamic_buffer_write(buf, NULL, sizeof(data2));
    printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    printf("\n");

    /* 测试写入数据的指针和传入的buf都为NULL */
    printf("测试写入数据的指针和传入的buf都为NULL\n");
    printf("%p\n", dynamic_buffer_write(NULL, NULL, sizeof(data2)));
    printf("\n");

    /* 测试创建新的buf，传入的data为NULL */
    printf("测试创建新的buf，传入的data为NULL\n");
    dynamic_buffer* new_buf = dynamic_buffer_new(NULL, 0);
    printf("创建的新buf: data: %.*s, length: %zu, capacity: %zu\n", (int)new_buf->len, new_buf->data, new_buf->len, new_buf->cap);

    /* 释放内存 */
    dynamic_buffer_free(buf);
    dynamic_buffer_free(new_buf);
    return 0;
}