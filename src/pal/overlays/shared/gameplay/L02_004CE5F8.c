/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Type2 {
    u8 pad0[0x8];
    f32 f8;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
    u8 padB0[0x48];
    f32 fF8;
} Type1;

extern f32 func_00454328(f32 angle, f32 step);
extern f32 math_cos(f32);

/* Advances the angle at fF8 by 0.12566371 and sets the z of f10 to fAC->f8 + 3 + 0.5 * `math_cos`(angle). */
void func_L02_004CE5F8(Type1 *o) {
    Type2 *s = o->fAC;
    vu0_q v;
    vu0_q zv;
    f32 z;

    o->fF8 = func_00454328(o->fF8, 0.12566371f);
    z = s->f8 + 3.0f + math_cos(o->fF8) * 0.5f;
    v = o->f10;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    o->f10 = v;
}
