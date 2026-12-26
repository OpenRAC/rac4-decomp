/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_c60_free_acc(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_c60_free_acc(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_c60_free_acc(angle[2], vf15);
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

#define TURN(v, m) vu0_turn4_row(v, (m)[0], (m)[1], (m)[2], (m)[3], acc)

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    s32 acc;
    out[0] = TURN(a[0], m);
    out[1] = TURN(a[1], m);
    out[2] = TURN(a[2], m);
    out[3] = TURN(a[3], m);
}

/* vu0_transpose, which here works out the first two rows first. */
static __inline__ void transpose(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2], d = in[3];
    vu0_q ab, ab2, cd, cd2;

    ab = vu0_low_pair(b, a);
    ab2 = vu0_high_pair(b, a);
    cd = vu0_low_pair(d, c);
    cd2 = vu0_high_pair(d, c);
    a = vu0_lower_pair(cd, ab);
    b = vu0_upper_pair(cd, ab);
    c = vu0_lower_pair(cd2, ab2);
    d = vu0_upper_pair(cd2, ab2);
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    vu0_q angle;
    u8 pad30[0xC];
    s32 flags;
} Joint;

extern void matrix_get_euler_angles(vu0_q *, vu0_q *);

/* Sets a joint's rotation to the turn from one set of Euler angles to another and its position
   to the point; stores the first angles when flag 2 is set. */
void joint_set_turn_between_angles(Joint *joint, vu0_q position, const vu0_q *from_angles, const f32 *to_angles) {
    vu0_q m[4];
    vu0_q inverse[4];
    vu0_q goal[4];
    vu0_q turn[4];

    euler_basis(m, (const f32 *)from_angles);
    vu0_store_unit(&m[3]);
    copy_rows(inverse, m);
    transpose(inverse, inverse);
    euler_basis(goal, to_angles);
    vu0_store_unit(&goal[3]);
    multiply(turn, goal, inverse);
    matrix_get_euler_angles(turn, (vu0_q *)joint);
    if (joint->flags & 2) {
        joint->angle = *from_angles;
    }
    joint->pos = position;
}
