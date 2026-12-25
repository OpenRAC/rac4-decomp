/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct ArmState {
    vu0_q f0;
    char _p10[0x1C];
    f32 f2C;
} ArmState;
typedef struct LookState {
    char _p0[0x50];
    vu0_q f50;
} LookState;
typedef struct SweepState {
    char _p0[0x30];
    f32 f30;
} SweepState;
typedef struct FollowState {
    vu0_q f0;
    s16 f10;
    char _p12[0x4E];
    LookState f60;
    char _pC0[0xC0];
    ArmState f180;
    char _p1B0[0x60];
    SweepState f210;
} FollowState;
typedef struct FollowCam {
    char _p0[0x70];
    FollowState *f70;
    char _p74[0x20];
    s32 f94;
} FollowCam;

extern f32 camera_arm_blend[1];

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones(), squares = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(squares, ones), saved));
}
/* Smooths the camera arm toward the step it moved this frame and keeps its length between the
   arm limit and the limit less the sweep shortening. */
void camera_arm_smooth_length(FollowCam *camera) {
    FollowState *follow = camera->f70;
    SweepState *sweep = &follow->f210;
    LookState *look = &follow->f60;
    ArmState *arm = &follow->f180;

    if (follow->f10 > 0) {

        f32 length_now;

        arm->f0 = vu0_lerp_xyz(arm->f0, vu0_sub_xyz(follow->f0, look->f50), vu0_load_x(camera_arm_blend[camera->f94]));
        length_now = length(arm->f0);
        if (arm->f2C < length_now) {
            length_now = arm->f2C;
            arm->f0 = vu0_resize_at(&arm->f0, length_now);
        } else if (length_now < arm->f2C - sweep->f30) {
            length_now = arm->f2C - sweep->f30;
            arm->f0 = vu0_resize_at(&arm->f0, length_now);
        }
        sweep->f30 = arm->f2C - length_now;
    }
}
