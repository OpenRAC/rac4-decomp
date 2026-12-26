/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 screen_fade_to_black(s32, s32);
s32 transition_scene_load(s32, s32);
extern s32 timed_screen_timer_short_view[];
#define D_221F40 (D_221F40_[0])

/* Level change routine that loads the scene chunk and sets a timer of 300. */
s32 level_change_begin_timed(u32 a0, u32 a1) {
    transition_scene_load(0, 0);
    screen_fade_to_black(6, 0);
    timed_screen_timer_short = 0x12C;
    return 1;
}
