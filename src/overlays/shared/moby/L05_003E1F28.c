/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Type2 *fAC;
} Type1;

extern f32 math_ease_cosine(f32 value);

// Sets the object's position z to fAC->f8 + `math_ease_cosine`(fAC->f4) * fAC->f0.
void func_L05_003E1F28(Type1 *object)
{
    Type2 *params = object->fAC;
    f32 z = params->f8 + math_ease_cosine(params->f4) * params->f0;
    vu0_q zv;
    vu0_q pos;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2 %1, %0" : "=j"(zv) : "r"((s64)*(s32 *)&z));
    __asm__("vaddx.z %0, $vf0, %1x" : "=j"(pos) : "j"(zv), "0"(object->f10));
    object->f10 = pos;
}
