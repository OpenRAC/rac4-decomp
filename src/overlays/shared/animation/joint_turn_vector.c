/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 angle[8];
    f32 parent_angle[7];
    s32 flags;
} Joint;

typedef struct {
    vu0_q r[4];
} Matrix;

extern Joint *moby_pvar_header_word08(Moby *);

static __inline__ void store_axis(vu0_q *p) {
    vu0_store_unit(p);
}
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    store_axis(&m[3]);
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


/* Turns a vector by a joint's own angles; a joint with a parent turns it back by the parent's and then by the object's. */
s32 joint_turn_vector(s32 unused, Moby *moby, vu0_q *input, vu0_q *output) {
    Joint *joint = moby_pvar_header_word08(moby);
    vu0_q frame[4];

    if (joint == 0) {
        *output = *input;
        return 0;
    }
    euler_basis(frame, joint->angle);
    if (joint->flags & 2) {
        vu0_q inv[4];
        vu0_q m[4];

        euler_basis(m, joint->parent_angle);
        inv[0] = m[0];
        inv[1] = m[1];
        inv[2] = m[2];
        inv[3] = vu0_axis_w();
        vu0_transpose(inv, inv);
        *output = vu0_turn(*input, inv);
        *output = vu0_turn(*output, moby->basis);
    } else {
        *output = vu0_turn(*input, frame);
    }
    return 1;
}
