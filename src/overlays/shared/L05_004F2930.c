/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "vu0.h"

extern f32 *func_L05_004F2B90(u8 *);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern u8 D_002237D0[];

vu0_q func_L05_004F2930(u8 *object, f32 x, f32 y, f32 z)
{
    u8 *p = *(u8 **)(object + 0xAC);
    f32 *angles = func_L05_004F2B90(object);
    vu0_q offset;
    vu0_q base;

    y = func_00453B10(y, angles[8]);
    z = func_00453B10(z, angles[9]);
    offset = func_004FE850(D_002237D0, x, y, z);
    base = *(vu0_q *)(p + 0x440);
    __asm__("vadd.xyz %0, %0, %1" : "+j"(base) : "j"(offset));
    return base;
}
