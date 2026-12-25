/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"

extern f32 math_approach(f32 *current, f32 target, f32 step);
extern f32 angle_approach_directed(f32 a, f32 b, f32 *p, s32 mode);
extern f32 angle_sub_directed(f32, f32, s32);
extern f32 angle_add(f32 angle, f32 step);

/* Approach the target angle and return the remaining turn. In mode 2, choose
 * a direction from the signs when the two angles are on opposite sides of zero. */
f32 angle_approach_accel(f32 *pos, f32 *vel, s32 mode, f32 target, f32 step, f32 accel, f32 max_speed)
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
    dist = angle_sub_directed(target, *pos, mode);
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
                angle_approach_directed(-speed, step, vel, 0);
            } else {
                angle_approach_directed(speed, step, vel, 0);
            }
        }
        if (__builtin_fabsf(*vel) < __builtin_fabsf(dist)) {
            *pos = angle_add(*vel, *pos);
        } else {
            *pos = target;
        }
    } else {
        *vel = *vel < 0.0f ? *vel + accel : *vel - accel;
        *pos = angle_add(*vel, *pos);
    }
    return angle_sub_directed(target, *pos, mode);
}
