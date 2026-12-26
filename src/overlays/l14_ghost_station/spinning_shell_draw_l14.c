/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_14.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern s32 D_00222628[2];
extern u8 spinning_shell_style[];
f32 spinning_shell_heading_l14 = 0.0f;
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern f32 angle_add(f32, f32);
extern void round_shell_draw(void *, vu0_q *, void *, s32, f32);

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sets three angles with only a heading. */
static __inline__ void set_heading(f32 *angle, f32 z) {
    angle[0] = 0.0f;
    angle[1] = 0.0f;
    angle[2] = z;
    angle[3] = 0.0f;
}

/* The sines and cosines of three angles, as pairs in one vector each. */
#define all_lanes(a, b, c, angle, vf15) \
    a = vu0_call_c60_vf((angle)[0], vf15); \
    b = vu0_call_c60_vf((angle)[1], vf15); \
    c = vu0_call_c60_vf((angle)[2], vf15)

/* The matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q a, b, c;

    all_lanes(a, b, c, angle, vf15);
    sc[0] = vec_x(a);
    sc[1] = vec_x(__builtin_prot3w(a));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(b);
    sc[1] = vec_x(__builtin_prot3w(b));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(c);
    sc[1] = vec_x(__builtin_prot3w(c));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Two halves of a constant vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Scales the xyz of a matrix row in place. */
static __inline__ void scale_row(vu0_q *row, vu0_q by) {
    *row = vu0_scale_xyz(*row, by);
}

/* Draws a turning model at a fixed place while it is in view, a little flattened, and turns it on. */
void spinning_shell_draw_l14(s32 frame_offset) {
    vu0_q matrix[4];
    f32 angle[4];
    vu0_q place = join(vu0_xy_const(0x434BB5C3, 0x445ABF5C), vu0_z_const(0x43B695C3));
    vu0_q side_scale;

    if (effect_sphere_is_visible(D_00222628, &place, 128.0f, 10.0f) != -1) {
        vu0_store_unit(&matrix[3]);
        set_heading(angle, spinning_shell_heading_l14);
        euler_basis(matrix, angle);
        matrix[3] = place;
        side_scale = vu0_const_x(0x41280000);
        scale_row(&matrix[0], side_scale);
        scale_row(&matrix[1], side_scale);
        scale_row(&matrix[2], vu0_const_x(0x41180000));
        round_shell_draw(D_00222628, matrix, spinning_shell_style, 6, (f32)((frame_offset + game_frame_count) % 60) / 60.0f);
        spinning_shell_heading_l14 = angle_add(0.0f, spinning_shell_heading_l14);
    }
}
