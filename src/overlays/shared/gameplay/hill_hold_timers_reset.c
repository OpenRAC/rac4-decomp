/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 hill_hold_timers[];

/* Clear ten consecutive 16-byte records. */
void hill_hold_timers_reset(void)
{
    s32 count = 9;
    u8 *record = hill_hold_timers;

    do {
        *(s32 *)(record + 0) = 0;
        count -= 1;
        *(s32 *)(record + 4) = 0;
        *(s32 *)(record + 8) = 0;
        *(s32 *)(record + 12) = 0;
        record += 16;
    } while (count >= 0);
}
