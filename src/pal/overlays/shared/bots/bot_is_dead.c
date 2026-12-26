#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when moby byte +0x69 is 7 and its state is 0x1B. */
s64 bot_is_dead(void *moby)
{
    s64 result;
    int matches;

    result = 0;
    if (*(u8 *)((u8 *)moby + 0x69) == 7) {
        matches = *(u8 *)((u8 *)moby + 0x20) == 0x1B;
        result = matches;
    }
    return result;
}
