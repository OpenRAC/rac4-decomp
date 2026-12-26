/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x2FC];
    f32 f2FC;
    u8 pad300[8];
    f32 tilt;
    u8 pad30C[0x3E0 - 0x30C];
    vu0_q joint_turns;
} WalkerVars;

extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);

/* The quaternion with the w lane of b taken from that of a. */
static __inline__ vu0_q sub_w(vu0_q a, vu0_q b) {
    __asm__("vsub.w %0, %1, %0" : "+j"(b) : "j"(a));
    return b;
}

/* The zero vector. */
static __inline__ vu0_q clear(void) {
    vu0_q zero;

    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(zero));
    return zero;
}

/* Stores a vector. */
static __inline__ void copy(vu0_q *dst, vu0_q src) {
    *dst = src;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Sets the turn of two joints and leans the next two against each other while a direction is held. */
void walker_update_joint_lean(void *moby, WalkerVars *vars, s32 buttons) {
    vu0_q turn, zero;
    vu0_q a, b, out;
    s32 i;

    for (i = 0; i < 2; i++) {
        *(vu0_q *)((u8 *)vars + i * 0x40 + 0x3E0) = vu0_axis_quat_of(1, vars->f2FC);
    }
    if (buttons & 0x28) {
        vars->tilt = MIN(vars->tilt + 0.041887905f, 0.26179942f);
    } else if (vars->tilt > 0.0f) {
        vars->tilt = MAX(vars->tilt - 0.0057595866f, 0.0f);
    }
    if (vars->tilt > 0.0f) {
        zero = clear();
        turn = vu0_axis_quat_of(0, vars->tilt);
        for (i = 0; i < 2; i++) {
            copy(&a, *(vu0_q *)((u8 *)vars + i * 0x40 + 0x460));
            copy(&b, turn);
            quat_multiply(&out, &a, &b);
            *(vu0_q *)((u8 *)vars + i * 0x40 + 0x460) = out;
            turn = sub_w(zero, turn);
        }
    }
}
