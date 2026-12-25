/* Not matching yet: BYTES 484/1012 (173 words differ) (tools/try_func.py func_0043EDB0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q f0;
    u8 pad10[0x10];
    union {
        vu0_q q;
        f32 lanes[4];
    } f20;
    vu0_q *f30;
    u8 pad34[0x20];
    s32 f54;
    u8 f58;
    u8 f59[3];
    u8 f5C;
    u8 pad5D[3];
    s32 f60;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern s32 D_0021DE10;
extern s32 D_00222328;
extern s32 D_00222ED8[];
extern s32 D_00222EE0;
extern s32 D_00222EE8;
extern s32 D_00222EEC;
extern vu0_q D_0023EB60[];
extern s32 func_004420A0(vu0_q *, s32, s32, f32);
extern s32 func_00444CE8(vu0_q *, vu0_q *, s32, s32);
extern s32 func_00472560(s32);
extern void func_004E7830(s32);

static __inline__ void set_up(vu0_q *up) {
    *up = vu0_rotated_axis();
}

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up;

    set_up(&up);
    return up;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 dot2(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}
/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ void set_unit(vu0_q *out, vu0_q v) {
    *out = unit_of(v);
}

static __inline__ f32 dotq(vu0_q a, const vu0_q *b) {
    return dot(a, *b);
}
/* Whether a piece rests: its flags say so at once, when it points up, or by chance. */
static __inline__ u8 idle(Vars *vars) {
    struct { u8 on; } skip; skip.on = 0;

    if ((vars->f60 & 1) || ((vars->f60 & 2) && dot2(vars->f0, up_axis()) > 0.0f) || ((vars->f60 & 8) && func_00472560(3) != 0) ||
        ((vars->f60 & 4) && func_00472560(2) != 0)) {
        skip.on = 1;
    }
    return skip.on;
}
/* Whether a corner is among those that touch the ground already. */
static __inline__ s32 touches(Vars *vars, s32 corner) {
    s32 found = 0;
    s32 k;

    for (k = 0; k < vars->f5C; k++) {
        if (vars->f59[k] == corner) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Tests the corners of a piece against the ground, except those that touch it already. Pushes the piece back
   out at the first one that went through and returns its index, or returns -1. */
s32 func_0043EDB0(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q middle, corner, past;
    s32 kind, near, i;
    f32 depth;

    if (idle(vars)) {
        return -1;
    }
    middle = vu0_turn(vars->f20.q, moby->fC0);
    middle = vu0_add_xyz(middle, moby->f10);
    D_00222328 = D_00222ED8[D_00222EEC] + D_00222EE8 - 0x8000;
    if (D_00222328 < D_00222EE0) {
        func_004E7830(1);
        D_00222328 = D_00222ED8[1 - D_00222EEC] + D_00222EE8 - 0x8000;
    }
    switch (D_0021DE10) {
    case 0x2A:
    case 0x2D:
        kind = 0xB20;
        break;
    case 0x29:
        kind = 0xD20;
        break;
    default:
        kind = 0x20;
        break;
    }
    near = func_004420A0(&middle, kind | 0x42, vars->f54, vars->f20.lanes[3]);
    if (near != 0) {
        for (i = 0; i < vars->f58; i++) {
            if (!touches(vars, i)) {
                corner = vu0_turn(vars->f30[i], moby->fC0);
                corner = vu0_add_xyz(corner, moby->f10);
                if (func_00444CE8(&middle, &corner, near, 0) != 0) {
                    past = vu0_sub_xyz(corner, D_0023EB60[0]);
                    set_unit(&D_0023EB60[2], D_0023EB60[2]);
                    past = vu0_resize_at(&D_0023EB60[2], -dotq(past, &D_0023EB60[2]));
                    moby->f10 = vu0_add_xyz(moby->f10, past);

                    return i;
                }
            }
        }
    } else {
        vars->f5C = 0;
    }
    return -1;
}
