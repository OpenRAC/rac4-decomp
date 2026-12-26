/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern char respawn_pickup_interface;

/* Return the data address and size for selector zero. */
void *respawn_pickup_get_interface(long a1, long selector, int *out_size)
{
    if (selector)
        return 0;
    *out_size = 12;
    return &respawn_pickup_interface;
}
