/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002227B8;

/* Return the address and write its size only when the second argument is zero. */
void *func_L01_005152A8(long a1, long index, int *size)
{
    if (index) return 0;
    *size = 4;
    return &D_002227B8;
}
