/* cflags: @divpad -O2 -G8 -ffast-math */
#include "common.h"
#include "names/levels.h"

extern f32 sqrtf(f32);

/* Limits a speed that would overshoot: when the remaining distance has its sign and is shorter
   than the braking distance, clamps it to the speed from which the deceleration stops there. */
void speed_clamp_to_braking_distance(f32 *speed, f32 distance, f32 deceleration) {
    f32 v = *speed;
    f32 t;
    f32 a;
    f32 lim;
    f32 lo;
    f32 r;

    if (v * distance <= 0.0f) {
        return;
    }
    if (distance == 0.0f) {
        return;
    }
    t = v * v;
    a = fabsf(distance);
    t = t / deceleration;
    if (a < t * 0.5f) {
        lim = (deceleration + deceleration) * distance;
        r = sqrtf(lim);
        lo = -r;
        r = (r < v) ? r : v;
        r = (r < lo) ? lo : r;
        *speed = r;
    }
}
