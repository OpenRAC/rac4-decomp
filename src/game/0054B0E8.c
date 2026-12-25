#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 rand_int(s32, s32);
extern void func_004F2728(s32, s32);
extern s32 splash_screen[];

// Resets the record at `splash_screen` for arg0 (90 at +0x4, `rand_int`(26, 35) at +0x10, 1.0 at
// +0x14), runs func_004F2728(0, 0) and returns 1.
s32 func_0054B0E8(s32 arg0) {
    splash_screen[2] = arg0;
    splash_screen[0] = 0;
    splash_screen[1] = 0x5A;
    *(f32 *)&splash_screen[5] = 1.0f;
    splash_screen[3] = 0;
    splash_screen[4] = rand_int(0x1A, 0x23);
    func_004F2728(0, 0);
    return 1;
}
