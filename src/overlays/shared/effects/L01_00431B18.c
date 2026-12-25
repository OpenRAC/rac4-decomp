/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002213E8;

/* Return the address and write its size only when the second argument is zero. */
void *func_L01_00431B18(long a1, long selector, int *out_size)
{
    if (selector) return 0;
    *out_size = 4;
    return &D_002213E8;
}
