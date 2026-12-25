/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_L00_00222390[];
extern void func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern void func_L01_005A4B20(void *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);

/* Sets off an explosion at a place, with the given sizes, and throws pieces around it when asked. */
void func_L02_00554A30(void *owner, vu0_q origin, vu0_q facing, f32 speed, f32 size, s32 width, s32 height, s32 pieces, f32 radius, vu0_q from, s32 count, f32 low, f32 high) {
    if (!vu0_moved(facing, D_L00_00222390[0], vu0_const_x(0))) {
        func_004FF0F0(facing, speed * (0.020000001f));
    }
    if (pieces) {
        func_L01_005A4B20(owner, origin, radius, count, 1, from, 3.0f, low, high, 0x50404040, 0, 180);
    }
    func_0041B550(origin, 0, 10, 5, 10, 20, 0, 0, size, 0.0f, 0.0f, 2.0f, 0, 0, (s16)width, (s16)height, 0, 0, 0x80800, 0,
                  0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0,
                  facing);
}
