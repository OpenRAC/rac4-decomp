#include "common.h"
#include "names/levels.h"
/* Counts frames and, after more than 900, resets the count and flags the invitation list for a
   new request. */
void mp_clan_join_screen_tick_refresh(void *screen) {
    s32 temp_v0;

    temp_v0 = (*(s32 *)((u8 *)(screen) + 0x260)) + 1;
    (*(s32 *)((u8 *)(screen) + 0x260)) = temp_v0;
    if ((f32) temp_v0 > 900.0f) {
        (*(s32 *)((u8 *)(screen) + 0x260)) = 0;
        (*(s8 *)((u8 *)(screen) + 0x264)) = 1;
    }
}
