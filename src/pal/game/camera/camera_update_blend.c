/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 p0[0x30];
    vu0_q f30;
    u8 p40[0x54];
    s32 f94;
} Cam;

typedef struct {
    f32 f0;
    f32 f4;
    u8 p8[8];
    f32 f10;
    f32 f14;
    u8 p18[8];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
} Blend;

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
extern void func_004FEE88(vu0_q *, Cam *);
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
s32 camera_update_blend(Cam *target_camera, Blend *blend) {
    f32 ease;
    vu0_q t;

    if (blend->f10 == 1.0f && blend->f0 == 1.0f) {
        return 1;
    }
    ease = math_lerp_cosine(0.0f, 1.0f, blend->f10);
    t = vu0_float_x(ease);
    add_to(&blend->f30, &cameras[target_camera->f94].q1C0, &blend->f30);
    blend->f40 = vu0_lerp_xyz(blend->f30, target_camera->f30, t);
    copy_q(&cameras[target_camera->f94].q0, &blend->f40);
    {
        vu0_q rot;

        func_004FEE88(&rot, target_camera);
        ease = math_lerp_cosine(0.0f, 1.0f, blend->f0);
        blend->f50 = quat_nlerp_shortest(blend->f20, rot, ease);
    }
    {
        vu0_q m[4];

        vu0_quat_matrix(m, blend->f50);
        matrix_store(cameras[target_camera->f94].m, m);
    }
    blend->f10 = blend->f10 + blend->f14 * 1.2f < 1.0f ? blend->f10 + blend->f14 * 1.2f : 1.0f;
    blend->f0 = blend->f0 + blend->f4 * 1.2f < 1.0f ? blend->f0 + blend->f4 * 1.2f : 1.0f;
    return 0;
}
