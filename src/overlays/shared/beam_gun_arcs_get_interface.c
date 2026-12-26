/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"
extern char D_002213F0;

/* Return the data address and size only for selector zero. */
void *beam_gun_arcs_get_interface(long a1, long selector, int *out_size)
{
    if (selector) return 0;
    *out_size = 16;
    return &D_002213F0;
}
