/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

extern s32 D_0021DDB8[1];
extern void func_L01_003CA6E0(void *, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32);

/* Draws the object's linked quads with a scroll phase that repeats every 60 frames. */
void func_L01_003CA630(void *object) {
    f32 age = D_0021DDB8[0] % 60;
    vu0_q zero = vu0_pair_const_q(0, 0);
    func_L01_003CA6E0(object, pcpyld_asm(vu0_pair_const_q(0xBF800000, 0x3F800000), zero), 0.0f, 3.0f, age / -60.0f, 0.2f, 13, -1, 0xFF204080, 1, 0.6f, 0.8f);
}
