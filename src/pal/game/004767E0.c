/* cflags: @divpad -ffast-math */
#include "common.h"

extern f32 func_004757A0(f32 *current, f32 target, f32 step);
extern f32 func_00475D18(f32 a, f32 b, f32 *p, s32 mode);
extern f32 func_00476548(f32, f32, s32);
extern f32 func_00454328(f32 angle, f32 step);

/* Angle form of func_004763B0: moves the angle *pos toward target through the angular velocity *vel and returns
 * the remaining difference given by func_00476548. Mode 2 picks the turn direction from the signs of target and
 * *pos (1 or -1 when they differ, else 0). */
f32 func_004767E0(f32 *pos, f32 *vel, s32 mode, f32 target, f32 step, f32 accel, f32 max_speed)
{
    f32 dist;
    f32 brake;
    f32 sq;
    f32 speed;

    if (mode == 2) {
        if ((target > 0.0f && *pos < 0.0f) || (target < 0.0f && *pos > 0.0f)) {
            mode = target < 0.0f ? -1 : 1;
        } else {
            mode = 0;
        }
    }
    dist = func_00476548(target, *pos, mode);
    if (*vel == 0.0f && dist == 0.0f) {
        return 0.0f;
    }
    if (*vel * dist >= 0.0f) {
        brake = *vel * *vel / accel * 0.5f;
        if (__builtin_fabsf(dist) < brake) {
            if (brake < __builtin_fabsf(dist) + __builtin_fabsf(*vel)) {
                func_004757A0(vel, 0.0f, accel);
            } else {
                func_004757A0(vel, 0.0f, accel * 1.1f);
            }
        } else {
            sq = (accel + accel) * dist;
            speed = __builtin_sqrtf(sq);
            speed = speed > max_speed ? max_speed : speed;
            if (dist < 0.0f) {
                func_00475D18(-speed, step, vel, 0);
            } else {
                func_00475D18(speed, step, vel, 0);
            }
        }
        if (__builtin_fabsf(*vel) < __builtin_fabsf(dist)) {
            *pos = func_00454328(*vel, *pos);
        } else {
            *pos = target;
        }
    } else {
        *vel = *vel < 0.0f ? *vel + accel : *vel - accel;
        *pos = func_00454328(*vel, *pos);
    }
    return func_00476548(target, *pos, mode);
}
