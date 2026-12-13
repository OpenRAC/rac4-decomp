/* cflags: @divpad */
#include "common.h"
#include "pal/effect_bounds.h"

extern s32 func_00453D20(void *);
extern void func_004915B0(void *);
extern s32 func_00454480(s32, s32, f32);

// Calls func_004915B0 when a lane of the 128-bit vector at +0x10 is outside 2..1021 or
// func_00453D20 on the s16 at +0xA returns non-zero; otherwise scales the float at +0xC by 0.99 (word
// at +0x20 set) or 0.95 and sets +0x4 to func_00454480(0x30FFFFFF or 0x603F1008, +0x4, (t - 1) / t), t = the s16.
void func_L00_00617D40(u8 *arg0) {
    s32 *data = (s32 *)(arg0 + 0x20);

    if ((u8)effect_outside_bounds(*(vu0_q *)(arg0 + 0x10)) || func_00453D20(arg0 + 0xA) != 0) {
        func_004915B0(arg0);
        return;
    }
    if (data[0] != 0) {
        *(f32 *)(arg0 + 0xC) *= 0.99f;
        *(s32 *)(arg0 + 4) = func_00454480(0x30FFFFFF, *(s32 *)(arg0 + 4),
                                           (f32)(*(s16 *)(arg0 + 0xA) - 1) / (f32)*(s16 *)(arg0 + 0xA));
    } else {
        *(f32 *)(arg0 + 0xC) *= 0.95f;
        *(s32 *)(arg0 + 4) = func_00454480(0x603F1008, *(s32 *)(arg0 + 4),
                                           (f32)(*(s16 *)(arg0 + 0xA) - 1) / (f32)*(s16 *)(arg0 + 0xA));
    }
}
