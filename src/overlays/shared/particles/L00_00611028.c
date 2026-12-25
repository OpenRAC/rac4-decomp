/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"

typedef struct Type2 {
    vu0_q f0;
    f32 f10;
    f32 f14;
    f32 *f18;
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
extern f32 fabsf(f32);

/* Moves by the velocity, spins fC, damps f34 into f30 and keeps f10's z on the ground at f38 once it is close;
 * counts fA down, fading the alpha a step each time it reaches zero, and frees the object at zero alpha. */
void func_L00_00611028(Type1 *o)
{
    vu0_q pos = o->f10;
    vu0_q vel = o->f20.f0;
    Type2 *p;
    f32 *ground;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(vel));
    o->f10 = pos;
    o->fC += 5880.0f;
    p = &o->f20;
    p->f14 *= 0.98f;
    p->f10 += p->f14;
    o->f8 = p->f10;
    ground = p->f18;
    if (ground != 0) {
        vu0_q cur = o->f10;

        if (fabsf(vec_z(cur) - *ground) < 0.2f) {
            f32 z = *ground + 0.02f;

            /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
            __asm__("qmtc2.ni %1, $vf2\n\tvaddx.z %0, $vf0, $vf2x"
                    : "+j"(cur)
                    : "r"((s64)*(s32 *)&z)
                    : "vf2");
            o->f10 = cur;
        }
    }
    if (--o->fA == 0) {
        o->fA = 1;
        o->f4 += 0xFF000000;
    }
    if (!(o->f4 & 0xFF000000)) {
        particle_free(o);
    }
}
