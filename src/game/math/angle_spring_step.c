#include "common.h"
#include "names/game.h"

extern f32 angle_add(f32, f32);
extern f32 angle_sub_directed(f32, f32, u8 *);
extern void math_spring_velocity(f32 *vel, f32 d, f32 a, f32 b, f32 c);
extern f32 angle_add(f32 a, f32 b);

/* from rac3-decomp's func_L01_00448728 */
f32 angle_spring_step(f32 *angle, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit) {
    f32 remaining;
    if (mode == 2) {
        if ((target > 0.0f && *angle < 0.0f) || (target < 0.0f && *angle > 0.0f)) {
            if (target < 0.0f) {
                mode = -1;
            } else {
                mode = 1;
            }
        } else {
            mode = 0;
        }
    }
    math_spring_velocity(velocity, ((f32 (*)(f32 target, f32 angle, s32 mode))angle_sub_directed)(target, *angle, mode), acceleration, damping, limit);
    *angle = angle_add(*angle, *velocity);
    remaining = ((f32 (*)(f32 target, f32 angle, s32 mode))angle_sub_directed)(target, *angle, mode);
    if (__builtin_fabsf(remaining) < limit * 0.01f) {
        *angle = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return remaining;
}
