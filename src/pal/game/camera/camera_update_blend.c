/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 p0[0x30];
    vu0_q position;
    u8 p40[0x54];
    s32 player_index;
} Camera;

typedef struct {
    f32 rotation_progress;
    f32 rotation_step;
    u8 p8[8];
    f32 position_progress;
    f32 position_step;
    u8 p18[8];
    vu0_q start_rotation;
    vu0_q start_position;
    vu0_q position;
    vu0_q rotation;
} CameraStraightBlend;

typedef struct {
    vu0_q q0;
    u8 p10[0x1B0];
    vu0_q q1C0;
    u8 p1D0[0x1C0];
    vu0_q m[4];
    u8 p3D0[0xA0];
} View;

extern View cameras[];
extern f32 math_lerp_cosine(f32, f32, f32);
extern void matrix_to_quaternion(vu0_q *, Camera *);
extern vu0_q quat_nlerp_shortest(vu0_q, vu0_q, f32);

static __inline__ void add_to(vu0_q *out, vu0_q *a, vu0_q *c) {
    *out = vu0_add_xyz(*a, *c);
}

static __inline__ void copy_q(vu0_q *out, vu0_q *in) {
    *out = *in;
}

static __inline__ void matrix_store(vu0_q *out, vu0_q *m) {
    __asm__("sqc2 $vf27, %0" : "=m"(out[0]));
    out[1] = m[1];
    out[2] = m[2];
}

/* Advances a camera transition by one frame, blending position and orientation toward the target
   camera. Returns 1 once both progress values have reached 1. */
s32 camera_update_blend(Camera *target_camera, CameraStraightBlend *blend) {
    f32 ease;
    vu0_q t;

    if (blend->position_progress == 1.0f && blend->rotation_progress == 1.0f) {
        return 1;
    }
    ease = math_lerp_cosine(0.0f, 1.0f, blend->position_progress);
    t = vu0_float_x(ease);
    add_to(&blend->start_position, &cameras[target_camera->player_index].q1C0, &blend->start_position);
    blend->position = vu0_lerp_xyz(blend->start_position, target_camera->position, t);
    copy_q(&cameras[target_camera->player_index].q0, &blend->position);
    {
        vu0_q rot;

        matrix_to_quaternion(&rot, target_camera);
        ease = math_lerp_cosine(0.0f, 1.0f, blend->rotation_progress);
        blend->rotation = quat_nlerp_shortest(blend->start_rotation, rot, ease);
    }
    {
        vu0_q m[4];

        vu0_quat_matrix(m, blend->rotation);
        matrix_store(cameras[target_camera->player_index].m, m);
    }
    blend->position_progress = blend->position_progress + blend->position_step * 1.2f < 1.0f ? blend->position_progress + blend->position_step * 1.2f : 1.0f;
    blend->rotation_progress = blend->rotation_progress + blend->rotation_step * 1.2f < 1.0f ? blend->rotation_progress + blend->rotation_step * 1.2f : 1.0f;
    return 0;
}
