/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type2 {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern f32 func_00473C78(f32 value);

/* Sets the z of the object's f10 vector to fAC->f14 - 6 * func_00473C78(fAC->f10). */
void func_L05_004C3888(Type1 *o) {
    Type2 *s = o->fAC;
    vu0_q v;
    vu0_q zv;
    f32 z;

    z = s->f14 + func_00473C78(s->f10) * -6.0f;
    v = o->f10;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    o->f10 = v;
}
