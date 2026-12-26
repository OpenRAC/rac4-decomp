/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the moby is in mode 2 and state 0x11. */
s64 shield_boss_is_dead(void *arg0) {
    s64 result = 0;

    if (*((u8 *)arg0 + 0x69) == 2) {
        s32 equal = *((u8 *)arg0 + 0x20) == 0x11;
        result = equal;
    }

    return result;
}
