/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Type2 {
    u8 pad0[0x1C4];
    f32 f1C4;
    u8 pad1C8[0x59C];
    f32 f764;
    u8 pad768[0x4];
    u8 f76C[0x10];
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x24];
    f32 f44;
    u8 pad48[0x22];
    u16 f6A;
    u8 pad6C[0x40];
    Type2 *fAC;
} Type1;

extern f32 func_004756D0(f32 first, f32 last, f32 fraction);
extern void func_L01_005533A8(void *, void *, void *, void *, s32, s32, s32, s32);
extern s32 D_00222C20;
extern char D_003AACF8[];

static inline f32 clamp(f32 value, f32 lower, f32 upper)
{
    value = value > upper ? upper : value;
    return value < lower ? lower : value;
}

static inline f32 fraction(f32 count, f32 total)
{
    return clamp(count / total, 0.0f, 1.0f);
}

/* Advances t = clamp(f6A / 250, 0, 1), sets z of f10 to fAC->f1C4 + t and updates f44; returns t >= 1. */
s32 func_L01_004A81F0(Type1 *o)
{
    Type2 *s = o->fAC;
    vu0_q v;
    vu0_q zv;
    f32 t;
    f32 z;

    t = fraction(o->f6A, 250.0f);
    z = s->f1C4 + t;
    v = o->f10;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    o->f10 = v;
    o->f44 = func_004756D0(s->f764, 0.0f, t);
    func_L01_005533A8(&D_00222C20, o, s->f76C, D_003AACF8, 10, 20, 0x60608080, 1);
    return t >= 1.0f;
}
