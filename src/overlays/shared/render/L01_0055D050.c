#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 draw_camera;
void tube_draw(s32 *, s32, s32, s32, s32, s32);

/* Calls `tube_draw` on `draw_camera`, mapping the last argument from 2 to 1, 0 to 2 and
   anything else to 0. */
void func_L01_0055D050(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 mapped_mode = 1;
    if (arg4 != 2) {
        mapped_mode = 2;
        if (arg4 != 0) mapped_mode = 0;
    }
    tube_draw(&draw_camera, arg0, arg1, arg2, arg3, mapped_mode);
}
