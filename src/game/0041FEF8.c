/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u8 pad40[0x430];
} CameraTrack;

typedef struct {
    vu0_q axis_x;
    vu0_q axis_y;
    vu0_q axis_z;
    vu0_q pos;
    u8 pad40[0x54];
    s32 track;
} Camera;

extern CameraTrack D_00229CE0[];
extern void func_0041FD80(Camera *, vu0_q *);
extern f32 func_00453958(f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(const vu0_q *a, const vu0_q *b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(*a, *b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v, s32 *acc) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), *acc), saved));
}

/* Returns the signed angle between the camera's axis and the line to a point look_height above the hero. */
f32 func_0041FEF8(Camera *camera, f32 look_height) {
    vu0_q pos, to_head;
    CameraTrack *track = &D_00229CE0[camera->track];
    f32 d, len, angle;
    s32 acc;

    func_0041FD80(camera, &pos);
    to_head = vu0_sub_xyz(vu0_add_xyz(vu0_scale_xyz(track->v[2], vu0_float_x(look_height)), pos), camera->pos);
    d = dot(&to_head, &camera->axis_y, &acc);
    to_head = vu0_sub_xyz(to_head, vu0_scale_xyz(camera->axis_y, vu0_float_x(d)));
    d = dot(&to_head, &camera->axis_x, &acc);
    len = length(to_head, &acc);
    if (len == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - func_00453958(d / len);
    if (dot(&to_head, &camera->axis_z, &acc) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
