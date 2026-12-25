/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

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

extern s32 current_level;
extern s32 D_00221348;
extern s32 D_00221E18[];
extern s32 display_list_cursor;
extern s32 D_00221E28;
extern s32 D_00221E2C;
extern vu0_q D_00239760[];
extern s32 func_004420A0(vu0_q *, s32, s32, f32);
extern s32 func_00444CE8(vu0_q *, vu0_q *, s32, s32);
extern s32 rand_below(s32);
extern void func_004E7830(s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The dot product of a vector and the vector at b. */
static __inline__ f32 dot_with(vu0_q a, const vu0_q *b) {
    return dot(a, *b);
}

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* How far an axis points up. */
static __inline__ f32 height_of(vu0_q axis) {
    vu0_q up = up_axis();

    return dot(axis, up);
}

/* The way from one point to the point at to. */
static __inline__ vu0_q way_to(const vu0_q *to, vu0_q from) {
    return vu0_sub_xyz(*to, from);
}

/* A vector scaled to length 1; a zero vector stays zero, and so does one that is not solid. */
static __inline__ vu0_q unit_of(vu0_q v, s32 solid) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize_if(p, solid);
    return r;
}

/* Stores the unit vector of v. */
static __inline__ void set_unit(vu0_q *out, vu0_q v, s32 solid) {
    *out = unit_of(v, solid);
}

/* Whether a piece rests: its flags say so at once, when it points up, or by chance. */
static __inline__ u8 idle(Vars *vars) {
    struct {
        u8 on;
    } skip;

    skip.on = 0;

    if ((vars->f60 & 1) || ((vars->f60 & 2) && height_of(vars->f0) > 0.0f) || ((vars->f60 & 8) && rand_below(3) != 0) ||
        ((vars->f60 & 4) && rand_below(2) != 0)) {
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
    Vars *pvars = moby->fAC;
    vu0_q middle, corner, past;
    s32 kind, nearby, corner_index;
    s32 solid, back;
    f32 depth;

    if (idle(pvars)) {
        return -1;
    }
    middle = vu0_turn(pvars->f20.q, moby->fC0);
    middle = vu0_add_xyz(middle, moby->f10);
    D_00221348 = D_00221E18[D_00221E2C] + D_00221E28 - 0x8000;
    if (D_00221348 < display_list_cursor) {
        func_004E7830(1);
        D_00221348 = D_00221E18[1 - D_00221E2C] + D_00221E28 - 0x8000;
    }
    switch (current_level) {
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
    nearby = func_004420A0(&middle, kind | 0x42, pvars->f54, pvars->f20.lanes[3]);
    if (nearby != 0) {
        solid = 1;
        for (corner_index = 0; corner_index < pvars->f58; corner_index++) {
            if (!touches(pvars, corner_index)) {
                corner = vu0_turn(pvars->f30[corner_index], moby->fC0);
                corner = vu0_add_xyz(corner, moby->f10);
                if (func_00444CE8(&middle, &corner, nearby, 0) != 0) {
                    past = way_to(&corner, D_00239760[0]);
                    set_unit(&D_00239760[2], D_00239760[2], solid);
                    back = 1;
                    depth = dot_with(past, &D_00239760[2]);
                    /* FAKEMATCH: a test that leaves no code. Its label ends a path of the first cse pass, so that the resize makes
                     * its ones again; loop.c then moves them out of the loop beside those of the normalize, as on the disc. */
                    if (back) {
                        depth = -depth;
                    } else {
                        depth = 0.0f;
                    }
                    past = vu0_resize_at(&D_00239760[2], depth);
                    moby->f10 = vu0_add_xyz(moby->f10, past);
                    return corner_index;
                }
            }
        }
    } else {
        pvars->f5C = 0;
    }
    return -1;
}
