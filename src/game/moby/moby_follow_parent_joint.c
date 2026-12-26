/* cflags: -mvu0-use-vf0-vf6 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
/* The hardware constant (0, 0, 0, 1). */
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
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    s32 acc;
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q p = a[0], q = a[1], r = a[2];

    out[0] = vu0_turn_row(p, x, y, z, acc);
    out[1] = vu0_turn_row(q, x, y, z, acc);
    out[2] = vu0_turn_row(r, x, y, z, acc);
}

typedef struct {
    f32 angle[4];
    vu0_q pos;
    f32 local[4];
    u8 pad30[0xC];
    s32 flags;
} Joint;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

extern Joint *moby_pvar_header_word08(Moby *);

/* Moves and turns an object by its parent's joint: the step in the parent's axes when the joint has angles of its own, then the turn. */
void moby_follow_parent_joint(Moby *moby, Moby *parent) {
    Joint *joint = moby_pvar_header_word08(parent);

    if (joint != 0) {
        vu0_q m[4];
        vu0_q step;

        euler_basis(m, joint->angle);
        vu0_store_unit(&m[3]);
        moby->pos = vu0_add_xyz(moby->pos, joint->pos);
        step = vu0_sub_xyz(moby->pos, parent->pos);
        moby->pos = step;
        if (joint->flags & 2) {
            vu0_q inverse[4];
            vu0_q local[4];

            euler_basis(local, joint->local);
            vu0_store_unit(&local[3]);
            copy_rows(inverse, local);
            vu0_transpose(inverse, inverse);
            moby->pos = vu0_turn(moby->pos, inverse);
            moby->pos = vu0_turn(moby->pos, parent->basis);
        } else {
            moby->pos = vu0_turn_self(step, m);
        }
        moby->pos = vu0_add_xyz(moby->pos, parent->pos);
        multiply(moby->basis, moby->basis, m);
    }
}
