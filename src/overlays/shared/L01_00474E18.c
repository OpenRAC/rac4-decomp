/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002219A0;

/* When the second argument is zero, writes 4 to the size output and returns the address of
   D_002219A0; otherwise returns 0. */
void *func_L01_00474E18(long a1, long a2, int *size_out)
{
    if (a2) return 0;
    *size_out = 4;
    return &D_002219A0;
}
