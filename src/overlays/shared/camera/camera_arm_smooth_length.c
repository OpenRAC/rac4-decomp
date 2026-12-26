/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct CameraArm {
    vu0_q offset;
    char _p10[0x1C];
    f32 distance;
} CameraArm;
typedef struct CameraLookPoint {
    char _p0[0x50];
    vu0_q pivot;
} CameraLookPoint;
typedef struct CameraSweep {
    char _p0[0x30];
    f32 shortening;
} CameraSweep;
typedef struct CameraFollowData {
    vu0_q f0;
    s16 f10;
    char _p12[0x4E];
    CameraLookPoint look_point;
    char _pC0[0xC0];
    CameraArm arm;
    char _p1B0[0x60];
    CameraSweep sweep;
} CameraFollowData;
typedef struct Camera {
    char _p0[0x70];
    CameraFollowData *follow_data;
    char _p74[0x20];
    s32 player_index;
} Camera;

extern f32 camera_arm_blend[1];

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones(), squares = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(squares, ones), saved));
}
/* Smooths the camera arm toward the step it moved this frame and keeps its length between the
   arm limit and the limit less the sweep shortening. */
void camera_arm_smooth_length(Camera *camera) {
    CameraFollowData *follow = camera->follow_data;
    CameraSweep *sweep = &follow->sweep;
    CameraLookPoint *look = &follow->look_point;
    CameraArm *arm = &follow->arm;

    if (follow->f10 > 0) {

        f32 length_now;

        arm->offset = vu0_lerp_xyz(arm->offset, vu0_sub_xyz(follow->f0, look->pivot), vu0_load_x(camera_arm_blend[camera->player_index]));
        length_now = length(arm->offset);
        if (arm->distance < length_now) {
            length_now = arm->distance;
            arm->offset = vu0_resize_at(&arm->offset, length_now);
        } else if (length_now < arm->distance - sweep->shortening) {
            length_now = arm->distance - sweep->shortening;
            arm->offset = vu0_resize_at(&arm->offset, length_now);
        }
        sweep->shortening = arm->distance - length_now;
    }
}
