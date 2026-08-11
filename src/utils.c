#include <stdlib.h>

/**
 * 实现说明: 通过位运算计算下一个大于等于num的2的整数次幂数
 */
size_t util_round_up_pow2(size_t num) 
{
    num--;
    num |= num >> 1;
    num |= num >> 2;
    num |= num >> 4;
    num |= num >> 8;
    num |= num >> 16;
#if __SIZEOF_SIZE_T__ == 8
    num |= num >> 32;
#endif
    num++;
    return num;
}

#include <stdio.h>

/**
 * 实现说明: 打印指定长度的2进制
 */
void hex_dump(const void *buf, size_t len)
{
    const unsigned char *p = (const unsigned char *)buf;
    size_t i;
    for(i = 0; i < len; i++)
    {
        if(i % 16 == 0)
        {
            if(i > 0)
            {
                //打印ascii列
                printf(" |");
                size_t j;
                for(j = i - 16; j < i; j++)
                {
                    unsigned char c = p[j];
                    if(c >= 32 && c <=126)
                        printf("%c", c);
                    else
                        printf(".");
                }
                printf("|\n");
            }
        }
        printf("%02x ", p[i]);
    }
    //剩余不足16字节的行补齐
    size_t remain = i % 16;
    if(remain > 0)
    {
        for(size_t k = remain; k < 16;k++) printf("   ");
        printf(" |");
        for(size_t j = i - remain; j < i; j++)
        {
            unsigned char c = p[j];
            if(c >=32 && c <=126) printf("%c",c);
            else printf(".");
        }
        printf("|\n");
    }
}