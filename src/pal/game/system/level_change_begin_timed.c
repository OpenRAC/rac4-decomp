/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

s32 screen_fade_to_black(s32, s32);
s32 transition_scene_load(s32, s32);
extern s32 timed_screen_timer_short_view[];
#define D_222040 (D_222040_[0])

/* Level change routine that loads the scene chunk and sets a timer of 250. */
s32 level_change_begin_timed(u32 a0, u32 a1) {
    transition_scene_load(0, 0);
    screen_fade_to_black(5, 0);
    timed_screen_timer_short = 0xFA;
    return 1;
}
