/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type2 {
    u8 pad0[0x598];
    f32 f598;
    u8 pad59C[0x58];
    f32 f5F4;
    u8 pad5F8[0x4];
    f32 f5FC;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern f32 func_00473C08(f32 start, f32 end, f32 t);

/* Blends fAC->f5F4 between -4 and -1.5 times fAC->f5FC by t, and sets the z of f10 to fAC->f598 plus it. */
void func_L01_004B8E58(Type1 *o, f32 t) {
    Type2 *s = o->fAC;
    vu0_q v;
    vu0_q zv;
    f32 z;

    s->f5F4 = func_00473C08(s->f5FC * -4.0f, s->f5FC * -1.5f, t);
    z = s->f598 + s->f5F4;
    v = o->f10;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    o->f10 = v;
}
