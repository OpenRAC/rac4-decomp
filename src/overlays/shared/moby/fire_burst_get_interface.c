/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"
extern char D_00221340;

/* Return the address and write its size only when the second argument is zero. */
void *fire_burst_get_interface(long a1, long selector, int *out_size)
{
    if (selector) return 0;
    *out_size = 4;
    return &D_00221340;
}
