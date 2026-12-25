/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_00220CA8;

/* Returns the address of D_00220CA8 and writes 4 to *size when type is 0, else returns 0. */
void *func_L01_003D78E0(long a1, long type, int *size)
{
    if (type) return 0;
    *size = 4;
    return &D_00220CA8;
}
