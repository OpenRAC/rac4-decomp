#include "common.h"
s32 func_L01_00475F18(f32, f32);                /* extern */

/* Draws the shot's streaks with its timer at +0xF6 (out of 15) as both strength values; the moby
   is passed through to the callee untouched. */
void func_L01_004769F8(void *moby) {
    f32 life;

    life = (f32) (*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0xF6)) / 15.0f;
    func_L01_00475F18(life, life);
}
