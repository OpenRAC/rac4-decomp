/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 D_002239D0;
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);
extern f32 rand_angle(void);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void shot_impact_ring_spawn(vu0_q, vu0_q);
extern void shot_impact_trail_spawn(vu0_q, vu0_q, vu0_q);

/* A quaternion scaled to length 1. */
static __inline__ vu0_q unit_quat(vu0_q q) {
    s32 acc;
    vu0_q sum = vu0_sum4_acc(vu0_mul(q, q), vu0_ones(), acc);

    __asm__("vrsqrt Q, $vf0w, %1x\n\tvwaitq\n\tvmulq.xyzw %0, %0, Q" : "+j"(q) : "j"(sum));
    return q;
}

/* The quaternion of a turn around a unit axis. */
static __inline__ void axis_quat(vu0_q *out, vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    vu0_q quat;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    *out = vu0_sub_y_w(quat, vu0_clear(), lanes);
}

/* Stores a vector through a pointer. */
static __inline__ void copy(vu0_q *dst, vu0_q src) {
    *dst = src;
}

/* Starts a ring and a trail along a direction, the ring turned by a random angle. */
void shot_impact_effect_spawn(vu0_q position, vu0_q direction) {
    vu0_q turn = unit_quat(quaternion_half_turn_between(&D_002239D0, direction, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1));
    vu0_q a, b, out;
    f32 angle = rand_angle();

    copy(&a, turn);
    axis_quat(&b, direction, angle);
    quat_multiply(&out, &a, &b);
    shot_impact_ring_spawn(position, out);
    shot_impact_trail_spawn(position, 0, direction);
}
