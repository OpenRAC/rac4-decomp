/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Pose {
    vu0_q basis[3];
    u8 pad30[0x40 - 0x30];
    f32 *angle;
    u8 pad44[0x4C - 0x44];
    u8 order;
} Pose;

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b, s32 *acc) {
    vu0_q x = b[0];
    vu0_q y = b[1];
    vu0_q z = b[2];
    vu0_q v0 = a[0];
    vu0_q v1 = a[1];
    vu0_q v2 = a[2];

    out[0] = vu0_turn_row(v0, x, y, z, *acc);
    out[1] = vu0_turn_row(v1, x, y, z, *acc);
    out[2] = vu0_turn_row(v2, x, y, z, *acc);
}

/* Joins a pose with a parent's rows, with the pose's own angles put in at the place its order says. */
void link_pose_combine(Pose *pose, vu0_q *parent, vu0_q *out) {
    s32 acc;

    if (pose->angle == 0) {
        multiply(out, pose->basis, parent, &acc);
    } else {
        vu0_q turn[3];
        vu0_q joined[3];

        euler_basis(turn, pose->angle);
        switch (pose->order & 0xC0) {
        case 0x40:
            multiply(joined, pose->basis, turn, &acc);
            multiply(out, joined, parent, &acc);
            break;
        case 0x80:
            multiply(joined, turn, pose->basis, &acc);
            multiply(out, joined, parent, &acc);
            break;
        default:
            multiply(joined, pose->basis, parent, &acc);
            multiply(out, joined, turn, &acc);
            break;
        }
    }
}
