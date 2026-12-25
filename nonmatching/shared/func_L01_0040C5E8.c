/* Not matching yet: SIZE ours 760 / disc 756 (tools/try_func.py func_L01_0040C5E8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "vu0.h"

typedef struct {
    u8 pad0[0x70];
    vu0_q f70;
    u8 pad80[0x30];
    f32 fB0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern f32 func_00453958(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ f32 clamp(f32 v, f32 limit) {
    v = v < limit ? v : limit;
    v = v < -limit ? -limit : v;
    return v;
}

typedef struct { vu0_q q; } Vector;

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    axis = vu0_scale_xyz(axis, vu0_float_x(pair[0]));
    axis = vu0_set_w(axis, vu0_from_quad(vu0_w_float(pair[1])));
    return axis;
}

static __inline__ vu0_q axis_quat2(const Vector *axis, f32 angle) {
    return axis_quat(axis->q, angle);
}

static __inline__ void set_cross(vu0_q *out, const vu0_q *in) {
    out[2] = cross(in[0], in[1]);
}

static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

static __inline__ vu0_q unit_own(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The other two axes of a frame from its first and the up direction. */
static __inline__ void frame_from(vu0_q *m, vu0_q front, const vu0_q *up) {
    m[1] = unit_of(cross(*up, front));
    set_cross(m, m);
}

/* Turns a moby towards a direction by at most a rate, with a limit on how fast it tips up or down. */
void func_L01_0040C5E8(Moby *moby, vu0_q dir, vu0_q up, f32 cosine, f32 rate, f32 tip) {
    Vars *vars = moby->fAC;
    f32 old = ((f32 *)&moby->fC0[0])[2];
    vu0_q quat = cross(vars->f70, dir);
    vu0_q axis = unit_of(quat);
    f32 size = length(vars->f70) * length(dir);
    f32 change;
    vu0_q front;

    if (size == 0.0f) {
        moby->fC0[0] = vars->f70;
    } else {
        f32 angle = 1.5707964f - func_00453958(cosine / size);
        angle = clamp(angle, rate * 0.017453292f);
        angle *= 0.5f;
        angle *= vars->fB0;
        quat = axis_quat(axis, angle);
        moby->fC0[0] = vu0_spin(vars->f70, vu0_scale(quat, vu0_root2_x()));
    }
    change = ((f32 *)&moby->fC0[0])[2] - old;
    if (tip < fabs_asm(change)) {
        ((f32 *)&moby->fC0[0])[2] = 0.0f < change ? old + tip : old - tip;
    }
    front = moby->fC0[0];
    vars->f70 = front;
    frame_from(moby->fC0, front, &up);
}
