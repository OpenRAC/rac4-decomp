#include "common.h"
#include "names/pal/levels.h"

// Counts up the word at +0x260; past 750 it resets it and sets the byte at +0x264.
void mp_clan_join_screen_tick_refresh(u8 *arg0) {
    if (++*(s32 *)(arg0 + 0x260) > 750.0f) {
        *(s32 *)(arg0 + 0x260) = 0;
        arg0[0x264] = 1;
    }
}
