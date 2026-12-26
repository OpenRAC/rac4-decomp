/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"

extern f32 moby_random_points_in_volumes(f32 *current, f32 target, f32 step);

/* Moves *pos toward target. With matching signs: when *pos * *pos / accel / 2 exceeds |target| it eases toward 0
 * with `moby_random_points_in_volumes` (step accel, or accel * 1.1 when that distance reaches |target| + |*pos|), else it eases toward
 * +-min(sqrt(2 * accel * target), max_speed) with step, then sets *pos to target unless |*pos| < |target|.
 * Otherwise it moves *pos by accel toward zero and clamps it at target. */
void math_velocity_approach_accel(f32 *pos, f32 target, f32 step, f32 accel, f32 max_speed) {
    f32 brake;
    f32 sq;
    f32 speed;

    if (target == 0.0f && *pos == 0.0f) {
        return;
    }
    if (*pos * target >= 0.0f && target != 0.0f) {
        brake = *pos * *pos / accel * 0.5f;
        if (__builtin_fabsf(target) < brake) {
            if (brake < __builtin_fabsf(target) + __builtin_fabsf(*pos)) {
                moby_random_points_in_volumes(pos, 0.0f, accel);
            } else {
                moby_random_points_in_volumes(pos, 0.0f, accel * 1.1f);
            }
        } else {
            sq = (accel + accel) * target;
            speed = __builtin_sqrtf(sq);
            speed = speed > max_speed ? max_speed : speed;
            if (target < 0.0f) {
                moby_random_points_in_volumes(pos, -speed, step);
            } else {
                moby_random_points_in_volumes(pos, speed, step);
            }
        }
        if (__builtin_fabsf(*pos) < __builtin_fabsf(target)) {
            return;
        }
        *pos = target;
        return;
    }
    *pos = *pos < 0.0f ? *pos + accel : *pos - accel;
    if (target < 0.0f && *pos < target) {
        *pos = target;
        return;
    }
    if (target > 0.0f && *pos > target) {
        *pos = target;
    }
}
