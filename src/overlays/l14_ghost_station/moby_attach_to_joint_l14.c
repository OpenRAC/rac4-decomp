/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

/* One matrix row (x, y, z, 0) from three floats. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the rotation made by the three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q a, b, c;

    a = vu0_call_c60(angle[0], vf15);
    b = vu0_call_c60(angle[1], vf15);
    c = vu0_call_c60(angle[2], vf15);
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

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Obj;

extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void moby_update_bounds(Obj *);

/* Places an object at an offset from another object's joint and turns it by a set of angles in that joint's frame. */
void moby_attach_to_joint_l14(void *parent, Obj *moby, s32 joint, vu0_q offset, const vu0_q *angles) {
    vu0_q joint_angles[1];
    vu0_q joint_matrix[4];
    vu0_q local_rows[3];
    s32 acc;

    joint_angles[0] = *angles;
    euler_basis(local_rows, (const f32 *)joint_angles);
    moby_joint_world_matrix(parent, joint, joint_matrix);
    {
        vu0_q origin = joint_matrix[3];
        offset = vu0_turn4_row(offset, joint_matrix[0], joint_matrix[1], joint_matrix[2], origin, acc);
        moby->position = vu0_add_xyz(offset, origin);
    }
    moby->rows[0] = vu0_turn_row(local_rows[0], joint_matrix[0], joint_matrix[1], joint_matrix[2], acc);
    {
        vu0_q *rows = moby->rows;
        rows[1] = vu0_turn_row(local_rows[1], joint_matrix[0], joint_matrix[1], joint_matrix[2], acc);
        rows[2] = vu0_turn_row(local_rows[2], joint_matrix[0], joint_matrix[1], joint_matrix[2], acc);
    }
    moby_update_bounds(moby);
}
