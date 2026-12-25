#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern f32 func_L00_005BD030(f32, f32);

/* Returns whether turning in the direction of the given sign moves the camera's yaw toward its
   target; 0 without a target. */
s32 camera_turn_is_toward_target(u8 *camera, f32 turn) {
    u8 *target = *(u8 **)(camera + 0x8C);

    if (target != 0) {
        vu0_q target_position = *(vu0_q *)(target + 0x10);
        vu0_q camera_position = *(vu0_q *)(camera + 0x30);
        return (turn * func_L00_005BD030(func_L00_005BCEC8(vec_x(target_position) - vec_x(camera_position), vec_y(target_position) - vec_y(camera_position)),
                                         *(f32 *)(camera + 0x40))) > 0.0f;
    }
    return 0;
}
