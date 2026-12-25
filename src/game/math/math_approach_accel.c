/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"

extern f32 math_approach(f32 *current, f32 target, f32 step);

/* Moves *pos toward target through the velocity *vel and returns the new velocity. */
f32 math_approach_accel(f32 *pos, f32 *vel, f32 target, f32 step, f32 accel, f32 max_speed)
{
    f32 dist = target - *pos;
    f32 brake;
    f32 sq;
    f32 speed;

    if (*vel == 0.0f && dist == 0.0f) {
        return 0.0f;
    }
    if (*vel * dist >= 0.0f) {
        brake = *vel * *vel / accel * 0.5f;
        if (__builtin_fabsf(dist) < brake) {
            if (brake < __builtin_fabsf(dist) + __builtin_fabsf(*vel)) {
                math_approach(vel, 0.0f, accel);
            } else {
                math_approach(vel, 0.0f, accel * 1.1f);
            }
        } else {
            sq = (accel + accel) * dist;
            speed = __builtin_sqrtf(sq);
            speed = speed > max_speed ? max_speed : speed;
            if (dist < 0.0f) {
                math_approach(vel, -speed, step);
            } else {
                math_approach(vel, speed, step);
            }
        }
        if (__builtin_fabsf(*vel) < __builtin_fabsf(dist)) {
            *pos = *pos + *vel;
            return *vel;
        }
        *pos = target;
        *vel = dist;
        return dist;
    }
    *vel = *vel < 0.0f ? *vel + accel : *vel - accel;
    *pos = *pos + *vel;
    return *vel;
}
