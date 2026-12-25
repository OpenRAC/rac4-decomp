/* Not matching yet: BYTES 8/564 (5 words differ) (tools/try_func.py func_L01_0046ECC0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xAC];
    u8 resting;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q up;
    u8 padF0[0x10];
} Moby;

extern Moby *D_00222D14;
extern s32 D_0021DDB8[2];
extern vu0_q D_00242360[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    s32 acc;

    vu0_normalize_sum(&r, vu0_sum_acc(vu0_square(r), vu0_ones(), acc));
    return r;
}

/* The square of a vector's length. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 apart(vu0_q a, vu0_q b) {
    s32 r = 1;

    if (!(length_squared(vu0_sub_xyz(a, b)) > 0.0001f)) {
        r = 0;
    }
    return (s16)r;
}

static __inline__ vu0_q unit_by(vu0_q *v) {
    vu0_q r[1];

    r[0] = *v;
    vu0_normalize(r);
    return r[0];
}
static __inline__ vu0_q unit_in(Moby *moby) {
    vu0_q v = moby->up;

    vu0_normalize(&v);
    return v;
}
static __inline__ s32 every(Moby *moby, s32 n) {
    return (moby - D_00222D14 + D_0021DDB8[0]) % n == 0;
}

static __inline__ s32 phase(Moby *moby, s32 n) {
    s32 id = moby - D_00222D14;

    return (id + D_0021DDB8[0]) % n;
}

/* Lets an object sink to the ground below it; returns 1 while it moves, 0 when it rests. */
s32 func_L01_0046ECC0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q top, bottom, up;

    if (vars->resting) {
        if (every(moby, 45)) {
            vars->resting = 0;
        }
        if (vars->resting) {
            return 0;
        }
    }
    up = unit_of(moby->up);
    top = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x3DCCCCCD)));
    bottom = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x3F800000)));
    if (!func_00441088(&top, &bottom, 2, 0, 0) || apart(moby->position, D_00242360[0])) {
    bottom = vu0_sub_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0x40400000)));
    if (func_00441088(&top, &bottom, 2, 0, 0)) {
        moby->position = func_004756E0(moby->position, D_00242360[0], 0.4f);
    } else {
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(up, vu0_const_x(0xBD4CCCCE)));
    }
    return 1;
    }
    vars->resting = 1;
    return 0;
}
