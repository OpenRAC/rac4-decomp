/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct HomingRocketVars {
    u8 pad0[0x60];
    vu0_q heading;
    u8 pad70[0x30];
    f32 turn_scale;
} HomingRocketVars;

typedef struct Moby {
    u8 pad0[0xAC];
    HomingRocketVars *pvars;
    u8 padB0[0x10];
    union {
        vu0_q q[3];
        f32 f[12];
    } fC0;
} Moby;

f32 fast_asin(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The side vector of a front and an up vector. */
static __inline__ vu0_q side_of(vu0_q front, const vu0_q *up) {
    return vu0_cross_xyz(front, *up, front);
}

/* Stores the second row of a matrix with length 1. */
static __inline__ void set_second(vu0_q *m, vu0_q v) {
    m[1] = unit_of(v);
}

/* Makes the third row of a matrix from the front and the second row. */
static __inline__ void set_third(vu0_q *m, vu0_q front) {
    m[2] = vu0_cross_xyz(m[1], front, m[1]);
}

/* Turns an object's front toward a direction by at most a rate, limits the change of its height and rebuilds its rows. */
void homing_rocket_steer(Moby *moby, vu0_q want, vu0_q up, f32 cosine, f32 rate, f32 climb) {
    HomingRocketVars *vars = moby->pvars;
    f32 z = moby->fC0.f[2];
    vu0_q quat = vu0_cross_xyz(want, vars->heading, want);
    vu0_q axis = unit_of(quat);
    f32 size = length_of(vars->heading) * length_of(want);
    f32 change;
    vu0_q front;

    if (size == 0.0f) {
        moby->fC0.q[0] = vars->heading;
    } else {
        f32 angle = 1.5707964f - fast_asin(cosine / size);
        f32 most = rate * 0.017453292f;

        angle = angle > most ? most : angle;
        angle = angle < -most ? -most : angle;
        angle *= 0.5f;
        angle *= vars->turn_scale;
        {
            f32 pair[2];
            s32 vf15, acc;

            vu0_sin_cos(angle, pair, vf15);
            quat = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
            quat = vu0_set_w(quat, vu0_w_float(pair[1]));
            moby->fC0.q[0] = vu0_spin_acc(vars->heading, vu0_scale(quat, vu0_root2_x()), acc);
        }
    }
    change = moby->fC0.f[2] - z;
    if (fabs_asm(change) > climb) {
        moby->fC0.f[2] = change > 0.0f ? z + climb : z - climb;
    }
    front = moby->fC0.q[0];
    vars->heading = front;
    want = side_of(front, &up);
    set_second(moby->fC0.q, want);
    set_third(moby->fC0.q, moby->fC0.q[0]);
}
