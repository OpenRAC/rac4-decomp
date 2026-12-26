/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

extern vu0_q *moby_joint_matrix(Moby *, s32);

/* Turns the four rows of a matrix by another one. */
static __inline__ void turn_all(vu0_q *m, const vu0_q *by) {
    vu0_q a = m[0], b = m[1], c = m[2], d = m[3];
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    m[0] = vu0_turn_clear(a, x, y, z, acc);
    m[1] = vu0_turn_clear(b, x, y, z, acc);
    m[2] = vu0_turn_clear(c, x, y, z, acc);
    m[3] = vu0_turn_clear(d, x, y, z, acc);
}

/* Gives a joint of an object as a matrix in the world, its place scaled by the object's own size. */
void moby_joint_world_matrix(Moby *moby, s32 joint, vu0_q *out) {
    f32 scale = moby->scale * (1.0f / 1024.0f);
    vu0_q *matrix = moby_joint_matrix(moby, joint);

    out[0] = matrix[0];
    out[1] = matrix[1];
    out[2] = matrix[2];
    out[3] = matrix[3];
    out[3] = vu0_scale_xyz(out[3], vu0_float_x(scale));
    turn_all(out, moby->basis);
    out[3] = vu0_add_xyz(out[3], moby->position);
}
