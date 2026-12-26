/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern vu0_q coll_hit_normal;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);

typedef struct {
    vu0_q q;
} Vector;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* Turns an object so that it stands upright on the surface under it. */
void hover_vehicle_align_to_ground(Moby *moby) {
    u32 axes = (u32)moby->basis;
    Vector start, end;
    vu0_q v;

    start.q = moby->position;
    start.q = vu0_add_xyz(start.q, *(vu0_q *)(axes + 0x20));
    end.q = moby->position;
    v = vu0_scale_xyz(*(vu0_q *)(axes + 0x20), vu0_const_x(0xC0000000)); end.q = vu0_add_xyz(end.q, v);
    if (coll_test_line(&start.q, &end.q, 4, moby, 0) != 0) {
        vu0_q *m;
        vu0_q side;
        v = unit_of(coll_hit_normal);
        m = moby->basis;
        m[2] = v;
        side = cross(v, m[0]);
        m[1] = side;
        m[0] = cross(side, v);
        matrix_get_euler_angles(m, &moby->fF0);
    }
}
