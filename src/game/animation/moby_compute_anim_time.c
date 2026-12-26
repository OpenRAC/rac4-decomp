#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Returns a value interpolated from the animation at +0x40 at the current frame: half the frame
   fraction times the first halfword of the frame's pair, plus a sixteenth of the second. */
f32 moby_compute_anim_time(u8 *moby) {
    f32 scalar0;
    u8 *ptr1;
    s32 value2;
    u8 *ptr3;
    s32 value4;
    f32 scalar5;
    u8 *ptr6;
    s16 value7;
    f32 scalar8;
    s16 value9;
    f32 scalar10;
    f32 scalar11;
    f32 scalar12;
    f32 scalar13;
    f32 scalar14;
    f32 scalar15;

    scalar0 = *(f32 *)(moby + 0x44);
    ptr1 = *(u8 **)(moby + 0x40);
    value2 = (s32)(scalar0);
    ptr3 = (ptr1 + 0x20);
    value4 = (value2 << 2);
    scalar5 = (f32)(value2);
    ptr6 = (u8 *)(value4 + (u32)ptr3);
    value7 = *(s16 *)(ptr6);
    scalar8 = (scalar0 - scalar5);
    value9 = *(s16 *)(ptr6 + 0x2);
    scalar10 = (f32)(value7);
    scalar11 = (f32)(value9);
    scalar12 = (scalar8 * scalar10);
    scalar13 = (scalar11 * 0.0625f);
    scalar14 = (scalar12 * 0.5f);
    scalar15 = (scalar13 + scalar14);
    return scalar15;
}
