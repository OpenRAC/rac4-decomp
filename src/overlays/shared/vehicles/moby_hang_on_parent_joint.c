/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

extern void moby_joint_world_matrix(void *, s32, vu0_q *);

/* a x b, with w from b. */
static __inline__ vu0_q cross_of(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Stores v scaled to length 1; a zero vector stays zero. */
static __inline__ void put_unit(vu0_q *to, vu0_q v) {
    vu0_normalize(&v);
    *to = v;
}

/* Makes the second row of a matrix from the other two. */
static __inline__ void set_second(vu0_q *m) {
    put_unit(&m[1], cross_of(m[2], m[0]));
}

/* Makes the first row of a matrix from the other two. */
static __inline__ void set_first(vu0_q *m) {
    put_unit(&m[0], cross_of(m[1], m[2]));
}

/* Turns the first row of an object to an angle on the ground plane. */
static __inline__ void turn_to(Moby *moby, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    moby->basis[0] = vu0_set_xyz(moby->basis[0], vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Hangs the object on the first joint of another one, turned around its third axis by an angle. */
void moby_hang_on_parent_joint(Moby *moby, void *parent, f32 angle) {
    vu0_q rows[4];

    moby_joint_world_matrix(parent, 0, rows);
    moby->basis[2] = rows[2];
    turn_to(moby, angle);
    moby->position = rows[3];
    set_second(moby->basis);
    set_first(moby->basis);
}
