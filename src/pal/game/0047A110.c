/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern s32 D_00222110__pal[2];
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

// Stores func_004FF8C0(D_00222110__pal, x, y, z) offset by offset (xyz) in out; w is the callee's.
void func_0047A110(vu0_q *out, vu0_q offset, f32 x, f32 y, f32 z)
{
    vu0_q pos;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(func_004FF8C0(D_00222110__pal, x, y, z)), "j"(offset));
    *out = pos;
}
