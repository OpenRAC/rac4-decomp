/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

s64 flyer_is_in_state_15_alive(void *moby)
{
    s64 result = 0;
    if ((*((u8 *) (((u8 *) (*((void **) (((u8 *) moby) + 0xAC)))) + 0x460))) == 0) {
        int matches = (*((u8 *) (((u8 *) moby) + 0x20))) == 0xF;
        result = matches;
    }
    return result;
}
