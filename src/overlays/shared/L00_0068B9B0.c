/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xE8];
    f32 fE8[1];
} Volumes;

extern Volumes *D_002202F8;
extern s32 D_00223060[2];
extern f32 D_002230CC;
extern vu0_q D_0022C8C0[4];
extern vu0_q D_0022C9E0;
extern vu0_q D_00336050[];
extern f32 func_00453958(f32);
extern f32 func_00453BA0(f32);
extern f32 func_00453C30(f32, f32);
extern f32 func_004539F0(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A point in the space of a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The volume of one speaker: full where the speaker's direction lies on a quarter's diagonal, negative on two
   of the four quarters, less with its height, and scaled by the listener's motion. */
f32 func_L00_0068B9B0(s32 i) {
    f32 angle, part, volume;
    vu0_q dir;

    dir = turned(D_00336050[i], D_0022C8C0);
    angle = func_004539F0(vec_x(dir), vec_y(dir));
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    volume = func_00453C30(angle, 1.5707964f);
    if (volume > 0.785398f) {
        volume = (1.0f - (volume - 0.785398f) / 0.785398f) * D_002202F8->fE8[i];
    } else {
        volume = volume / 0.785398f * D_002202F8->fE8[i];
    }
    if (angle > 4.712389f || (angle > 1.5707964f && angle < 3.1415927f)) {
        volume = -volume;
    }
    dir = unit_of(D_00336050[i]);
    angle = func_00453BA0(func_00453958(dot(D_0022C9E0, dir)) + 1.5707964f);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    part = func_00453C30(angle, 3.1415927f);
    if (part > 1.5707964f) {
        part = 1.0f - (part - 1.5707964f) / 1.5707964f;
    } else {
        part = part / 1.5707964f;
    }
    volume *= part;
    part = length(*(vu0_q *)D_00223060);
    part = (part - fabs_asm(dot(*(vu0_q *)D_00223060, D_0022C9E0))) * D_002230CC;
    if (part < 0.0f) {
        volume *= part;
    }
    return volume;
}
