/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns -ffast-math */
#include "vu0.h"

extern f32 func_00525B60(u8 *obj, vu0_q *vel);
extern void func_00525DE8(u8 *obj, vu0_q *out, vu0_q *in, f32 amount);
extern void func_00525E98(u8 *obj, vu0_q *out, vu0_q *in, f32 amount);

// Slows the velocity at 0x1A0 by amount and adds it to the position at 0x130, or clears it when nearly still.
void func_00520D40(u8 *obj, f32 amount)
{
    vu0_q *vel = (vu0_q *)(obj + 0x1A0);
    f32 speed = func_00525B60(obj, vel);
    f32 rest;
    vu0_q pos;

    if (speed > 0.001f) {
        func_00525DE8(obj, vel, vel, 0.0f);
        rest = speed - amount;
        func_00525E98(obj, vel, vel, rest > 0.0f ? rest : 0.0f);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(*(vu0_q *)(obj + 0x130)), "j"(*vel));
        *(vu0_q *)(obj + 0x130) = pos;
    } else {
        qzero(vel);
    }
}
