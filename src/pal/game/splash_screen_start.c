#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 rand_int_pal(s32, s32);
extern void transition_scene_load(s32, s32);
extern s32 splash_screen[];

// Resets the record at `splash_screen` for arg0 (75 at +0x4, `rand_int_pal`(26, 35) at +0x10, 1.0 at
// +0x14), runs `transition_scene_load`(0, 0) and returns 1.
s32 splash_screen_start(s32 arg0) {
    splash_screen[2] = arg0;
    splash_screen[0] = 0;
    splash_screen[1] = 0x4B;
    *(f32 *)&splash_screen[5] = 1.0f;
    splash_screen[3] = 0;
    splash_screen[4] = rand_int_pal(0x1A, 0x23);
    transition_scene_load(0, 0);
    return 1;
}
