#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "dynamic_buffer.h"
#include "fixed_buffer.h"
#include "utils.h"

int main()
{
    uint64_t time1 = util_get_current_ms();
    sleep(1);
    printf("%lld\n", util_get_current_ms() - time1);
    return 0;
}