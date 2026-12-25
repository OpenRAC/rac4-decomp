#include "common.h"

extern u8 *func_00490968(s32);
typedef int s128_00462FD0 __attribute__((mode(TI)));
typedef struct {
    s128_00462FD0 v;
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1A;
    f32 f1C;
} Sub_00462FD0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00462FD0 f10;
    Sub_00462FD0 sub;
} Part_00462FD0;
extern u8 *D_0027096C[];
extern u8 func_001633D0(void);

/* Allocates a spark particle of type 21 with a velocity, color, lifetime and size. Returns 0
   when the lifetime is 0 or no particle is free. From rac3-decomp's func_L01_00466588. */
Part_00462FD0 *func_00492150(s128_00462FD0 *position, s128_00462FD0 *velocity, s32 color, s32 a3, s32 life, s32 t1, f32 size) {
    Part_00462FD0 *particle;
    Sub_00462FD0 *vars;
    if (life == 0) {
        return 0;
    }
    particle = ((Part_00462FD0 * (*)(s32))func_00490968)(21);
    if (particle != 0) {
        particle->f10 = *position;
        particle->f4 = color;
        particle->f1 = 0;
        particle->fC = size;
        particle->f9 = 164;
        particle->f3 = 72;
        particle->f8 = func_001633D0();
        particle->f2 = *D_0027096C[0];
        vars = &particle->sub;
        particle->fA = life;
        vars->f18 = life;
        vars->f1C = size;
        vars->f10 = color;
        vars->f14 = a3;
        vars->f1A = t1;
        vars->v = *velocity;
    }
    return particle;
}
