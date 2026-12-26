/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -ffast-math */
#include "vu0.h"
#include "names/game.h"

extern f32 hero_get_ground_speed(u8 *obj, vu0_q *vel);
extern void hero_set_point_height(u8 *obj, vu0_q *out, vu0_q *in, f32 amount);
extern void hero_set_ground_length(u8 *obj, vu0_q *out, vu0_q *in, f32 amount);

// Slows the velocity at 0x1A0 by amount and adds it to the position at 0x130, or clears it when nearly still.
void hero_brake_ground_velocity(u8 *obj, f32 amount)
{
    vu0_q *vel = (vu0_q *)(obj + 0x1A0);
    f32 speed = hero_get_ground_speed(obj, vel);
    f32 rest;
    vu0_q pos;

    if (speed > 0.001f) {
        hero_set_point_height(obj, vel, vel, 0.0f);
        rest = speed - amount;
        hero_set_ground_length(obj, vel, vel, rest > 0.0f ? rest : 0.0f);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(*(vu0_q *)(obj + 0x130)), "j"(*vel));
        *(vu0_q *)(obj + 0x130) = pos;
    } else {
        qzero(vel);
    }
}
