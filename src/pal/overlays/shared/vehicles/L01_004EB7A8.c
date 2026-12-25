/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad0[0x74];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
} Status;

typedef struct {
    u8 pad0[0x2E0];
    Status *f2E0;
    u8 pad2E4[0x60];
    f32 lean;
    f32 bend;
    u8 pad34C[0x1D4];
    vu0_q lean_turn;
    u8 pad530[0x30];
    vu0_q bend_turn;
} Vars;

extern s32 D_0021EE54[2];

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Makes the quaternion of a turn by angle about the axis with the given number. */
static __inline__ void axis_turn(vu0_q *out, s32 axis, f32 angle) {
    s32 vf15;

    *out = vu0_turn_axis(axis, angle, vf15);
}

/* Leans and bends the moby's upper body to the pose its status asks for, and marks the moby while it is not upright. */
void func_L01_004EB7A8(Moby *moby, Vars *vars) {
    f32 lean = -0.9599311f;
    f32 bend = -0.7853982f;

    if (vars->f2E0->f2B8) {
        lean = 0.0f;
        bend = -0.2617994f;
    }
    if (vars->f2E0->f2BC || (vars->f2E0->f2B8 && !D_0021EE54[0] && !D_0021EE54[1])) {
        bend = 0.0f;
        if (!vars->f2E0->f2B8) {
            lean = -0.31415927f;
        }
    }
    if (vars->lean != lean) {
        f32 delta = lean - vars->lean;
        f32 step;

        if (delta > 0.0f) {
            step = MAX(delta * 0.071686104f, 0.015707964f);
            if (step > delta) {
                vars->lean = lean;
            } else {
                vars->lean += step;
            }
        } else {
            step = MIN(delta * 0.052982014f, -0.015707964f);
            if (step < delta) {
                vars->lean = lean;
            } else {
                vars->lean += step;
            }
        }
        axis_turn(&vars->lean_turn, 1, vars->lean);
    }
    if (vars->bend != bend) {
        f32 delta = bend - vars->bend;
        f32 step;

        if (delta > 0.0f) {
            step = MAX(delta * 0.071686104f, 0.017453294f);
            if (step > delta) {
                vars->bend = bend;
            } else {
                vars->bend += step;
            }
        } else {
            step = MIN(delta * 0.052982014f, -0.017453294f);
            if (step < delta) {
                vars->bend = bend;
            } else {
                vars->bend += step;
            }
        }
        axis_turn(&vars->bend_turn, 1, vars->bend);
    }
    if (vars->lean == 0.0f && vars->bend == 0.0f) {
        moby->flags &= 0xFFFC;
    } else {
        moby->flags |= 3;
    }
}
