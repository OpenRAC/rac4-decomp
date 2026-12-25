/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

extern void *D_003A4870;

/* For selector 8, stores 36 and returns the address of a data table; otherwise 0. */
int func_L06_0049B938(int a1, int selector, u32 *size)
{
    if (selector != 8)
        return 0;
    *size = 36;
    return (unsigned int)&D_003A4870;
}
