/* Not matching yet: SIZE ours 1156 / disc 1164 (tools/try_func.py func_L00_0068CCE0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    f32 f34[2];
    f32 f3C;
    f32 f40[2];
    f32 f48;
    f32 f4C;
} Type1;

typedef struct {
    f32 v[3];
} Row;

extern Type1 D_004CD450;
Type1 *D_002202F8 = &D_004CD450;
f32 D_00220308 = 0.0f;
extern u8 D_0021DE31;
extern f32 D_00223020[2];
extern f32 D_00223030[2];
extern f32 D_00223040[2];
extern f32 D_00223050[2];
extern f32 D_002230B8;
extern f32 D_002230BC;
extern f32 D_002230C0;
extern Row D_00336540[];
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern f32 func_00453958(f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 longer(vu0_q v, const f32 *length) {
    s32 r = 1;

    if (!(dot(v, v) > *length * *length)) {
        r = 0;
    }
    return r;
}

static __inline__ void negate(Row *r) {
    r->v[1] = -r->v[1];
}

static __inline__ void putq(f32 *out, const vu0_q *a, const vu0_q *b, const f32 *r) { *out = dot(*a, *b) * *r; }
static __inline__ void addq(f32 *out, const vu0_q *a, const vu0_q *b, const f32 *r) { *out += dot(*a, *b) * *r; }
/* A vector made as long as a limit. */
static __inline__ vu0_q cut(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Turns a movement of the camera into the drift of the background layers. */
void func_L00_0068CCE0(vu0_q position, vu0_q *axes) {
    vu0_q turn, move, side;
    f32 angle;
    Type1 *state;
    s32 i, j;

    move = position;
    move = vu0_sub_xyz(move, *(vu0_q *)D_00223020);
    if ((u8)longer(move, &D_002202F8->f30)) {
        move = cut(move, D_002202F8->f30);
    }
    *(vu0_q *)D_00223020 = position;
    *(vu0_q *)D_00223050 = move;
    turn = axes[0];
    turn = vu0_sub_xyz(turn, *(vu0_q *)D_00223030);
    if ((u8)longer(turn, &D_002202F8->f3C)) {
        turn = cut(turn, D_002202F8->f3C);
    }
    *(vu0_q *)D_00223030 = axes[0];
    side = vu0_sub_xyz(*(vu0_q *)D_00223040, vu0_scale_xyz(axes[0], vu0_float_x(dot(*(vu0_q *)D_00223040, axes[0]))));
    vu0_normalize(&side);
    angle = func_00453B58(func_00453958(dot(axes[2], side)), 1.5707964f);
    if (angle > 0.0f) {
        angle -= D_00220308;
        angle = fmax_asm(angle, 0.0f);
        state = D_002202F8; if (angle > state->f48) {
            angle = state->f48;
        }
    } else {
        angle += D_00220308;
        angle = fmin_asm(angle, 0.0f);
        state = D_002202F8; if (angle < -state->f48) {
            angle = -state->f48;
        }
    }
    if (angle != 0.0f) {
        angle *= state->f4C;
        if (dot(axes[1], side) > 0.0f) {
            D_002230B8 = func_00453B58(D_002230B8, angle);
        } else {
            D_002230B8 = func_00453B10(D_002230B8, angle);
        }
    }
    *(vu0_q *)D_00223040 = axes[2];
    D_002230BC = func_00453928(D_002230B8);
    D_002230C0 = func_00453940(D_002230B8);
    for (i = 0; i < 2; i++) {
Row *row = &D_00336540[i];
f32 *out = D_00336540[i].v;
        for (j = 0; j < 3; j++) {
Type1 *t;
do {
t = D_002202F8;
putq(out, &axes[j], &move, &t->f34[i]);
out++;

} while (0);
t = D_002202F8;
addq(&row->v[j], &axes[j], &turn, &t->f40[i]);
        }
    }
    if (D_0021DE31 != 0) {
        for (i = 0; i < 2; i++) {
            negate(&D_00336540[i]);
        }
    }
}
