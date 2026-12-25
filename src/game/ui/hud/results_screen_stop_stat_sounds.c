/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 sound_stop_by_index(s32, s32);

/* Stops the five sounds 0x30 to 0x34 used by the stat rows. */
void results_screen_stop_stat_sounds(void) {
    sound_stop_by_index(0x30, 0);
    sound_stop_by_index(0x32, 0);
    sound_stop_by_index(0x31, 0);
    sound_stop_by_index(0x33, 0);
    sound_stop_by_index(0x34, 0);
}
