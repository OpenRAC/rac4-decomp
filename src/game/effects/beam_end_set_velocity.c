/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct { vu0_q f0, position, velocity, f30; } BeamEnd;

extern vu0_q direction_turn_towards(vu0_q, vu0_q, s32, f32);

/* The squared length of a vector. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Gives one end of a pair a velocity from a push, turned towards the other end by at most the angle given. */
void beam_end_set_velocity(BeamEnd *ends, s32 i, vu0_q to, vu0_q from, f32 speed, f32 angle) {
    vu0_q dir = vu0_sub_xyz(to, from);

    vu0_normalize(&dir);
    if (!(length2(dir) < 0.1f)) {
        vu0_q gap;

        ends[i].velocity = vu0_scale_xyz(dir, vu0_float_x(speed));
        gap = vu0_sub_xyz(ends[i ^ 1].position, ends[i].position);
        vu0_normalize(&gap);
        ends[i].velocity = direction_turn_towards(ends[i].velocity, gap, 0, angle);
        ends[i].velocity = vu0_scale_xyz(ends[i].velocity, vu0_scalar(*(s32 *)&speed));
    }
}
