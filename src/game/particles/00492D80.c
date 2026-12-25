#include "common.h"
#include "names/game.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 q;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
} Type2;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    f32 fC;
    union {
        u128 q;
        f32 f[4];
    } f10;
    Type2 f20;
} Type1;

extern f32 rand_range(f32 a0, f32 a1);
extern void *func_00490968(s32);
extern u8 *D_002709A4[];

/* Allocates a gray particle of type 0x23 with a random size and stores its velocity, two mode
   values and its starting height (0 when the first mode is 2). Returns it, or 0. */
Type1 *func_00492D80(u128 *position, u128 *velocity, s32 a2, s32 a3) {
    Type1 *particle = func_00490968(0x23);
    if (particle != 0) {
        Type2 *vars;
        particle->f10.q = *position;
        particle->f1 = 0;
        vars = &particle->f20;
        particle->f4 = 0x80808080;
        particle->f9 = 0x12;
        particle->f3 = 0x44;
        particle->fC = rand_range(10500.0f, 16800.0f);
        particle->f2 = *D_002709A4[0];
        vars->q = *velocity;
        vars->f14 = a3;
        vars->f10 = a2;
        vars->f18 = particle->f10.f[2];
        if (a2 == 2) {
            vars->f18 = 0.0f;
        }
        vars->f1C = rand_range(0.0029166667f, 0.005f);
    }
    return particle;
}
