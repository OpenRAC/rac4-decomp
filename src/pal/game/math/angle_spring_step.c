/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/levels/shared/L01_004485E0.c func_L01_00448728.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"

extern f32 angle_sub_directed(f32, f32, s32);
extern void math_spring_velocity(f32 *, f32, f32, f32, f32);
extern f32 angle_add_pal(f32, f32);
/* Springs angle *pos toward target through *vel and returns the turn left, snapping within 1% of
   c. In mode 2 the direction follows the signs when the angles lie on opposite sides of zero. */
f32 angle_spring_step(f32 *position, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit)
{
    f32 difference;
    if (mode == 2) {
        if ((target > 0.0f && *position < 0.0f) ||
            (target < 0.0f && *position > 0.0f)) {
            if (target < 0.0f)
                mode = -1;
            else
                mode = 1;
        } else
            mode = 0;
    }
    math_spring_velocity(velocity, angle_sub_directed(target, *position, mode),
                  acceleration, damping, limit);
    *position = angle_add_pal(*position, *velocity);
    difference = angle_sub_directed(target, *position, mode);
    if (__builtin_fabsf(difference) < limit * 0.01f) {
        *position = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return difference;
}
