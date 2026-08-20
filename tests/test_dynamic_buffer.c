#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynamic_buffer.h"
#include "utils.h"

int main() 
{
    // /* 正常创建 */
    // printf("测试正常创建\n");
    // char data[] = "Hello, World!";
    // printf("初始buf数据: %s, 预期len: %zu\n", data, sizeof(data));
    // dynamic_buffer* buf = dynamic_buffer_new(data, sizeof(data));
    // printf("创建的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    // printf("\n");

    // /* 修改创建好的buf，新的数据大小刚好等于cap */
    // printf("测试修改创建好的buf，新的数据大小刚好等于cap\n");
    // char data1[] = "123456789123456";
    // printf("修改buf数据: %s, 预期len: %zu\n", data1, sizeof(data1));
    // buf = dynamic_buffer_write(buf, data1, sizeof(data1));
    // printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    // printf("\n");

    // /* 修改创建好的buf，新的数据大小刚好大于cap */
    // printf("测试修改创建好的buf，新的数据大小刚好大于cap\n");
    // char data2[] = "1234567891234567";
    // printf("修改buf数据: %s, 预期len: %zu\n", data2, sizeof(data2));
    // buf = dynamic_buffer_write(buf, data2, sizeof(data2));
    // printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    // printf("\n");

    // /* 测试写入数据的指针为NULL */
    // printf("测试写入数据的指针为NULL\n");
    // buf = dynamic_buffer_write(buf, NULL, sizeof(data2));
    // printf("修改数据后的实际buf: data: %.*s, length: %zu, capacity: %zu\n", (int)buf->len, buf->data, buf->len, buf->cap);
    // printf("\n");

    // /* 测试写入数据的指针和传入的buf都为NULL */
    // printf("测试写入数据的指针和传入的buf都为NULL\n");
    // printf("%p\n", dynamic_buffer_write(NULL, NULL, sizeof(data2)));
    // printf("\n");

    // /* 测试创建新的buf，传入的data为NULL */
    // printf("测试创建新的buf，传入的data为NULL\n");
    // dynamic_buffer* new_buf = dynamic_buffer_new(NULL, 0);
    // printf("创建的新buf: data: %.*s, length: %zu, capacity: %zu\n", (int)new_buf->len, new_buf->data, new_buf->len, new_buf->cap);
    // /*equal测试*/

    // /* 两个指针均为NULL */
    // printf("两个指针均为NULL\n");
    // printf("返回值：%d 期望值：%d \n",dynamic_buffer_equal(NULL,NULL),0);

    // /*仅 buf2 为 NULL*/
    // printf("仅buf2为 NULL\n");
    // dynamic_buffer *buf1 = (dynamic_buffer*)calloc(1,sizeof(dynamic_buffer));
    // buf1->cap = 3;
    // buf1->len = 3;
    // char temp1[] = "abc";
    // memcpy(buf1->data,temp1,3);
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,NULL),0);

    // /*仅 buf1 为 NULL*/
    // printf("仅buf1为 NULL\n");
    // dynamic_buffer *buf2 = (dynamic_buffer*)calloc(1,sizeof(dynamic_buffer));
    // buf2->cap = 3;
    // buf2->len = 3;
    // char temp2[]="abc";
    // memcpy(buf2->data,temp2,3);
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(NULL,buf2),0);

    // /*buf1与buf2完全相等*/
    // printf("buf1与buf2完全相等\n");
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,buf2),1);

    // /*buf1与buf2长度不同*/
    // printf("buf1与buf2长度不同\n");
    // strncpy(buf2->data,"ab",sizeof(dynamic_buffer));
    // buf2->cap=2;
    // buf2->len=2;
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,buf2),0);

    // /*buf1与buf2长度相同但数据不同*/
    // printf("buf1与buf2长度相同但数据不同\n");
    // strncpy(buf2->data,"aBc",sizeof(dynamic_buffer));
    // buf2->cap=3;
    // buf2->len=3;
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,buf2),0);

    // /*buf1与buf2非空，但内部data为NULL的测试*/
    // printf("buf1与buf2非空,但内部data为NULL的测试\n");
    // strncpy(buf2->data," ",sizeof(dynamic_buffer));
    // strncpy(buf1->data," ",sizeof(dynamic_buffer));
    // buf2->cap=0;
    // buf2->len=0;
    // buf1->cap=0;
    // buf1->len=0;
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,buf2),1);

    // /*buf1与buf2长度不同但数据部分相同的测试*/
    // printf("buf1与buf2长度不同但数据部分相同的测试\n");
    // strncpy(buf2->data,"abcde",sizeof(dynamic_buffer));
    // strncpy(buf1->data,"abc",sizeof(dynamic_buffer));
    // buf1->cap=3;
    // buf1->len=3;
    // buf2->cap=5;
    // buf2->len=5;
    // printf("实际值：%d 期望值：%d \n",dynamic_buffer_equal(buf1,buf2),0);

    // /*自身比较测试*/
    // printf("自身比较测试\n");
    // strncpy(buf2->data,"aBc",sizeof(dynamic_buffer));
    // buf2->cap=3;
    // buf2->len=3;
    // printf("实际值：%d 期望值：%d \n\n",dynamic_buffer_equal(buf2,buf2),1);

    // char append_data[] = "123";
    // dynamic_buffer* append_buf = dynamic_buffer_new(append_data, sizeof(append_data));
    // printf("append_buf: data: %.*s, length: %zu, capacity: %zu\n", (int)append_buf->len, append_buf->data, append_buf->len, append_buf->cap);
    // append_buf = dynamic_buffer_append(append_buf, "123", sizeof("123"));
    // printf("append_buf: data: %.*s, length: %zu, capacity: %zu\n", (int)append_buf->len, append_buf->data, append_buf->len, append_buf->cap);
    // hex_dump(append_buf->data, append_buf->len);
    // printf("\n");
    /* 释放内存 */
    // dynamic_buffer_free(buf);
    // dynamic_buffer_free(new_buf);
    dynamic_buffer* buf = dynamic_buffer_new("123456", strlen("123456"));
    dynamic_buffer_consume(buf, 3);
    util_hex_dump(buf->data, buf->len);
    return 0;
}