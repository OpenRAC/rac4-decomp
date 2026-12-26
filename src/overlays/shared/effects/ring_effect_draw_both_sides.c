/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 ring_effect_texture_id = 0x17;
extern s32 draw_camera;
extern f32 math_atan2(f32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[0x7A];
    u8 *vars;
    u8 padB0[0x20];
    vu0_q axis;
} Moby;

typedef struct {
    u8 pad0[0x40];
    f32 phase;
} Vars;

/* The length of the x and y parts of a vector. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);

    return vu0_read_x(root);
}

/* Builds the three rows of a rotation matrix from angles. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    vu0_store_unit(&m[3]);
}

/* Draws the moby's scrolling ring effect twice, ahead of it and behind it along its axis; the phase in its variables wraps at 7. */
void ring_effect_draw_both_sides(Moby *moby) {
    vu0_q m[4];
    f32 angle[4];
    Vars *vars = (Vars *)moby->vars;
    vu0_q axis;
    vu0_q place;
    vu0_q way;
    vu0_q row;

    if (vars == 0 || moby->f31 == 0) {
        return;
    }
    vars->phase += 0.1f;
    if (vars->phase >= 7.0f) {
        vars->phase -= 7.0f;
    }
    axis = moby->axis;
    angle[0] = 0.0f;
    angle[1] = -math_atan2(flat_length(axis), vec_z(axis)) + -1.5707964f;
    angle[2] = math_atan2(vec_x(axis), vec_y(axis));
    angle[3] = 1.0f;
    euler_basis(m, angle);
    m[3] = vu0_add_xyz(moby->position, vu0_scale_xyz(axis, vu0_const_x(0x40200000)));
    m[2] = vu0_scale_xyz(m[2], vu0_const_x(0x40200000));
    tube_draw(&draw_camera, m, ring_effect_texture_id, 0x80084010, 5, 0, vars->phase);
    row = vu0_scale_xyz(m[2], vu0_const_x(0xBF800000));
    way = vu0_scale_xyz(moby->axis, vu0_const_x(0xC0200000));
    place = vu0_add_xyz(moby->position, way);
    m[2] = row;
    m[3] = place;
    tube_draw(&draw_camera, m, ring_effect_texture_id, 0x80084010, 5, 0, vars->phase);
}
