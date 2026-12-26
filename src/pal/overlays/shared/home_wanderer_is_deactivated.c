/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the pvar byte at 0x460 is 0 and the moby is in state 3, else 0. */
s64 home_wanderer_is_deactivated(void *moby)
{
    s64 result = 0;
    if ((*((u8 *) (((u8 *) (*((void **) (((u8 *) moby) + 0xAC)))) + 0x460))) == 0) {
        int matches = (*((u8 *) (((u8 *) moby) + 0x20))) == 3;
        result = matches;
    }
    return result;
}
