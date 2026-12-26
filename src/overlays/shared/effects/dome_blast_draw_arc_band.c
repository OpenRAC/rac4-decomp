/* cflags: -mvu0-use-vf0-vf15 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"

extern void dome_blast_draw_sphere_band(vu0_q *, f32, f32, f32, s32, s32, s32, f32);

/* A row of a matrix from its three numbers. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of a turn by three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    /* One line: GCC then makes one word of the two zero angles. */
    a = vu0_call_c60(angle[0], vf15), b = vu0_call_c60(angle[1], vf15), c = vu0_call_c60(angle[2], vf15);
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

/* Builds a matrix from a turn about the third axis applied to the given matrix, scales it,
   places it at the position and draws an arc on it with `dome_blast_draw_sphere_band`. */
void dome_blast_draw_arc_band(vu0_q *position, vu0_q *matrix, s32 texture, s32 color, f32 angle, f32 scale, f32 low, f32 high, f32 extra, f32 sweep) {
    vu0_q angles[1];
    vu0_q turned[4];
    vu0_q result[4];
    f32 *a = (f32 *)angles;
    s32 acc;
    vu0_q x, y, z, w;

    a[0] = 0.0f;
    a[1] = 0.0f;
    a[2] = angle;
    a[3] = 1.0f;
    vu0_store_unit(&turned[3]);
    euler_basis(turned, a);
    x = matrix[0];
    y = matrix[1];
    z = matrix[2];
    w = matrix[3];
    result[0] = vu0_turn4_row(turned[0], x, y, z, w, acc);
    result[1] = vu0_turn4_row(turned[1], x, y, z, w, acc);
    result[2] = vu0_turn4_row(turned[2], x, y, z, w, acc);
    result[3] = vu0_turn4_row(turned[3], x, y, z, w, acc);
    result[0] = vu0_scale_xyz(result[0], vu0_float_x(scale));
    result[1] = vu0_scale_xyz(result[1], vu0_float_x(scale));
    result[2] = vu0_scale_xyz(result[2], vu0_float_x(scale));
    result[3] = *position;
    dome_blast_draw_sphere_band(result, sweep, low, high, texture, color, 1, extra);
}
