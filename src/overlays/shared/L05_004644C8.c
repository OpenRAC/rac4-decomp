/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

extern void *D_003A2D00;

/* For selector 6, stores the size 208 and returns the address of D_003A2D00; otherwise returns
   0. */
int func_L05_004644C8(int a1, int selector, u32 *size)
{
    if (selector != 6)
        return 0;
    *size = 208;
    return (unsigned int)&D_003A2D00;
}
