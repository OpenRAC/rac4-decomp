/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Vars {
    u8 pad000[0x358];
    Moby *aligned;
} Vars;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Bone;

extern void moby_joint_world_matrix(Moby *, s32, Bone *);
extern void moby_update_bounds(Moby *);

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The sine and the cosine of an angle. */
#define SIN_COS(pair, angle)                          \
    {                                                 \
        vu0_q lanes_ = vu0_c60_acc(angle, vf15, acc); \
        pair[0] = vec_x(lanes_);                      \
        pair[1] = vec_x(__builtin_prot3w(lanes_));    \
    }

/* Turns an object to its heading at the place of the part it sits on. */
void ridden_vehicle_orient_on_part(Moby *moby, Vars *unused, f32 heading) {
    f32 angle[4] __attribute__((aligned(16)));
    Bone bone;
    f32 sc[2];
    Moby *owner = moby->vars->aligned;
    s32 vf15, acc;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    moby_joint_world_matrix(owner, 0, &bone);
    moby->position = bone.position;
    bone.basis[2] = vu0_neg_xyz(bone.basis[2]);
    SIN_COS(sc, 0.0f);
    bone.basis[0] = vu0_set_xyz(bone.basis[0], vu0_join(vu0_quad_floats(sc[1], sc[0]), vu0_pair_const_q(0, 0)));
    bone.basis[2] = vu0_cross_acc(bone.basis[0], bone.basis[1], bone.basis[0], acc);
    bone.basis[1] = vu0_cross_acc(bone.basis[2], bone.basis[0], bone.basis[2], acc);
    qzero_r(angle);
    angle[2] = heading;
    SIN_COS(sc, angle[0]);
    sx = sc[0];
    cx = sc[1];
    SIN_COS(sc, angle[1]);
    sy = sc[0];
    cy = sc[1];
    SIN_COS(sc, angle[2]);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = make_row(cy * cz, cy * sz, -sy);
    moby->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    moby->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    moby_update_bounds(owner);
}
