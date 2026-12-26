/* cflags: -mvu0-use-vf0-vf15 -mno-split-addresses -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    f32 f40;
    f32 f44;
    u8 pad48[0x18];
    f32 f60;
    s32 f64;
    u8 pad68[0x18];
    s32 f80;
    u8 pad84[8];
    s32 f8C;
    u8 pad90[0x10];
    vu0_q fA0;
    s32 fB0;
    f32 pitch_max;
    f32 pitch_min;
    u8 padBC[0x34];
    vu0_q view_direction;
    u8 pad100[0x40];
    vu0_q target_point;
} Camera;

extern vu0_q D_00222010;
extern void camera_place_around_pivot(Camera *, vu0_q, vu0_q);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
/* A row (x, y, z, 0). */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three angles to the basis of the camera. */
static __inline__ void euler_basis(Camera *camera, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    camera->basis[0] = make_row(cy * cz, cy * sz, -sy);
    camera->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    camera->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Points the camera along the given heading and pitch at the given place, and keeps the pitch
 * within the camera's limits. */
void camera_place_at_heading(Camera *camera, vu0_q *target, f32 yaw, f32 pitch) {
    f32 angle[4];
    f32 limited;

    camera->f44 = 0.0f;
    qzero_r(&camera->fA0);
    camera->f40 = yaw;
    camera->f64 = 0;
    camera->f60 = pitch;
    angle[0] = 0.0f;
    angle[1] = pitch;
    angle[2] = yaw;
    angle[3] = 0.0f;
    euler_basis(camera, angle);
    camera->f80 = 0;
    camera->f8C = 0;
    camera->fB0 = 0;
    camera->position = *target;
    camera->target_point = *target;
    camera_place_around_pivot(camera, *target, *target);
    limited = camera->f60;
    limited = limited > camera->pitch_max ? camera->pitch_max : limited;
    limited = limited < camera->pitch_min ? camera->pitch_min : limited;
    camera->f60 = limited;
    camera->view_direction = vector_from_angles(&D_00222010, 1.0f, camera->f40, -camera->f60);
}
