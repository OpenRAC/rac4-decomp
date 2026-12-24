/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct { vu0_q f0, f10, f20, f30; } End;

extern vu0_q func_00477F80(vu0_q, vu0_q, s32, f32);

/* The squared length of a vector. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Gives one end of a pair a velocity from a push, turned towards the other end by at most the angle given. */
void func_0041CB98(End *ends, s32 i, vu0_q to, vu0_q from, f32 speed, f32 angle) {
    vu0_q dir = vu0_sub_xyz(to, from);

    vu0_normalize(&dir);
    if (!(length2(dir) < 0.1f)) {
        vu0_q gap;

        ends[i].f20 = vu0_scale_xyz(dir, vu0_float_x(speed));
        gap = vu0_sub_xyz(ends[i ^ 1].f10, ends[i].f10);
        vu0_normalize(&gap);
        ends[i].f20 = func_00477F80(ends[i].f20, gap, 0, angle);
        ends[i].f20 = vu0_scale_xyz(ends[i].f20, vu0_scalar(*(s32 *)&speed));
    }
}
