/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

/* A row of a matrix from its three lanes. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rows of the matrix that turns by three angles, z first, then y, then x. */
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
}

typedef struct {
    u8 pad00[0x3C];
    s32 flags;
} Joint;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Joint *moby_pvar_header_word08(Moby *);
extern void matrix_get_euler_angles(vu0_q *, void *);

/* The three axes of an object, with the row (0, 0, 0, 1) behind them. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    vu0_store_unit(&out[3]);
}

/* The same basis from three angles already read. */
static __inline__ void euler_xyz(vu0_q *m, f32 x, f32 y, f32 z) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_c60_free_acc(x, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_c60_free_acc(y, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_c60_free_acc(z, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The product of two matrices: the rows of a by the matrix with the rows x, y, z and w. */
static __inline__ void multiply_rows(vu0_q *out, const vu0_q *a, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    s32 acc;

    out[0] = vu0_turn4_row(a[0], x, y, z, w, acc);
    out[1] = vu0_turn4_row(a[1], x, y, z, w, acc);
    out[2] = vu0_turn4_row(a[2], x, y, z, w, acc);
    out[3] = vu0_turn4_row(a[3], x, y, z, w, acc);
}

/* Takes a point and three angles from the axes of an object's joint to the world: the point goes out, the turn to a quaternion. */
s32 moby_joint_offset_to_world(s32 unused, Moby *moby, vu0_q point, const f32 *angle, vu0_q *out, void *turn) {
    Joint *joint = moby_pvar_header_word08(moby);
    vu0_q basis[4];
    vu0_q x, y, z, w;

    if (joint == 0) {
        return 0;
    }
    if (joint->flags & 0x40) {
        euler_basis(basis, moby->angle);
        vu0_store_unit(&basis[3]);
    } else {
        copy_rows(basis, moby->basis);
    }
    x = basis[0];
    y = basis[1];
    z = basis[2];
    w = basis[3];
    *out = vu0_turn(point, basis);
    *out = vu0_add_xyz(*out, moby->pos);
    {
        vu0_q m[4];

        vu0_store_unit(&m[3]);
        euler_xyz(m, angle[0], angle[1], angle[2]);
        multiply_rows(m, m, x, y, z, w);
        matrix_get_euler_angles(m, turn);
    }
    return 1;
}
