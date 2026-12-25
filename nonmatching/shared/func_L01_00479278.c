/* Not matching yet: BYTES 127/756 (62 words differ) (tools/try_func.py func_L01_00479278 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef struct { Vec r[3]; } Mat; typedef struct { vu0_q q; } S; typedef struct { S r[3]; } MatS; typedef struct { vu0_q r[3]; } MatQ;

typedef struct Vars {
    u8 pad0[0x60];
    vu0_q f60;
    u8 pad70[0x30];
    f32 fA0;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0x10];
    union {
        vu0_q q[3];
        f32 f[12];
    } fC0;
} Moby;

f32 func_00453958(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) { vu0_q sv_[2]; s32 acc_;  return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc_), sv_)); 
}

/* A vector turned around a unit axis. */
static __inline__ vu0_q turned(vu0_q in, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    axis = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
    axis = vu0_set_w(axis, vu0_w_float(pair[1]));
    return vu0_spin(in, vu0_scale(axis, vu0_root2_x()));
}

/* A vector turned around a unit axis. */
static __inline__ vu0_q turned_at(const vu0_q *in, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    axis = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
    axis = vu0_set_w(axis, vu0_w_float(pair[1]));
    return vu0_spin(*in, vu0_scale(axis, vu0_root2_x()));
}

/* A vector turned around a unit axis. */
static __inline__ vu0_q turned_b(const vu0_q *in, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    axis = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
    axis = vu0_set_w(axis, vu0_w_float(pair[1]));
    axis = vu0_scale(axis, vu0_root2_x());
    return vu0_spin(*in, axis);
}

/* A vector turned around a unit axis. */
static __inline__ vu0_q turned_c(const vu0_q *in, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q root = vu0_root2_x();

    vu0_sin_cos(angle, pair, vf15);
    axis = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
    axis = vu0_set_w(axis, vu0_w_float(pair[1]));
    return vu0_spin(*in, vu0_scale(axis, root));
}

/* The rows of a matrix from its front row and a rough up vector. */
static __inline__ void set_rows(vu0_q *m, vu0_q front, vu0_q up) {
    m[1] = unit_of(vu0_cross_xyz(front, up, front));
    m[2] = vu0_cross_xyz(m[1], m[0], m[1]);
}

static __inline__ void unit_1(Mat *m, vu0_q v) { vu0_q r = v; vu0_normalize(&r); m->r[1] = *(Vec *)&r; }
static __inline__ void unit_2(MatS *m, vu0_q v) { vu0_q r = v; vu0_normalize(&r); m->r[1] = *(S *)&r; }
static __inline__ void unit_3(vu0_q *m, vu0_q v) { vu0_q r = v; vu0_normalize(&r); *(Vec *)(m + 1) = *(Vec *)&r; }
static __inline__ void third(vu0_q *m, vu0_q front) { m[2] = vu0_cross_xyz(m[1], front, m[1]); }
static __inline__ void third2(vu0_q *m, Moby *moby) { m[2] = vu0_cross_xyz(m[1], moby->fC0.q[0], m[1]); }
static __inline__ void both(Mat *m, Moby *moby, vu0_q v) { vu0_q *q = (vu0_q *)m; unit_1(m, v); q[2] = vu0_cross_xyz(q[1], moby->fC0.q[0], q[1]); }
static __inline__ void both2(Mat *m, Moby *moby, vu0_q front, vu0_q up) { vu0_q *q = (vu0_q *)m; vu0_q r = vu0_cross_xyz(front, up, front); vu0_normalize(&r); m->r[1] = *(Vec *)&r; q[2] = vu0_cross_xyz(q[1], moby->fC0.q[0], q[1]); }
/* Turns an object's front toward a direction by at most a rate, limits the change of its height and rebuilds its rows. */
void func_L01_00479278(Moby *moby, vu0_q want, vu0_q up, f32 cosine, f32 rate, f32 climb) {
    Vars *vars = moby->fAC;
    f32 z = moby->fC0.f[2];
    vu0_q axis = unit_of(vu0_cross_xyz(want, vars->f60, want));
    f32 size = length_of(vars->f60) * length_of(want);
    f32 change;

    if (size == 0.0f) {
        moby->fC0.q[0] = vars->f60;
    } else {
        f32 angle = 1.5707964f - func_00453958(cosine / size);
        f32 most = rate * 0.017453292f;

        angle = angle < most ? angle : most;
        angle = angle < -most ? -most : angle;
        angle *= 0.5f;
        angle *= vars->fA0;
        moby->fC0.q[0] = turned_at(&vars->f60, axis, angle);
    }
    change = moby->fC0.f[2] - z;
    if (fabs_asm(change) > climb) {
        moby->fC0.f[2] = change > 0.0f ? z + climb : z - climb;
    }
    {
        vu0_q front = moby->fC0.q[0];

        vars->f60 = front;
        unit_1((Mat *)&moby->fC0, vu0_cross_xyz(front, up, front));
        moby->fC0.q[2] = vu0_cross_xyz(moby->fC0.q[1], moby->fC0.q[0], moby->fC0.q[1]);
    }
}
