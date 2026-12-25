/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type2 {
    vu0_q f0;
    f32 f10;
    f32 f14;
} Type2;

typedef struct Type1 {
    u8 pad0[0x4];
    u32 f4;
    u8 f8;
    u8 pad9;
    s16 fA;
    f32 fC;
    vu0_q f10;
    Type2 f20;
} Type1;

extern void particle_free(void *);

/* Moves by the velocity, damps f34 into f30, counts fA down and fades the colour with it. */
void func_L00_00611DF0(Type1 *o)
{
    vu0_q pos = o->f10;
    vu0_q vel = o->f20.f0;
    Type2 *p;
    s32 n;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(vel));
    o->f10 = pos;
    o->fC += 5880.0f;
    p = &o->f20;
    p->f14 *= 0.98f;
    p->f10 += p->f14;
    o->f8 = p->f10;
    o->fA--;
    if (o->fA <= 0) {
        particle_free(o);
    }
    n = o->fA;
    if (n > 0x40) {
        o->f4 = ((0x80 - n) << 24) | 0x808080;
    } else {
        o->f4 = (n << 24) | 0x808080;
    }
}
