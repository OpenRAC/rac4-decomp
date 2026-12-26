/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis_held.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Joint;

typedef struct {
    u8 pad0[0x1D0];
    f32 jump_time;
    u8 pad1D4[4];
    f32 bend;
    u8 pad1DC[0x2D0 - 0x1DC];
    vu0_q body_offset;
    u8 pad2E0[0x10];
    Joint joints[4];
} WingedVehicleVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    WingedVehicleVars *vars;
} Moby;

extern f32 lerp_float_pal(f32, f32, f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ void lift(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Bends the four joints of an object and shifts its base with the course of its jump, moving the bend a part of the way each frame. */
void winged_vehicle_bend_joints(Moby *moby) {
    WingedVehicleVars *vars = moby->vars;
    f32 target_bend, progress, bend_step;

    if (moby->state != 4) {
        target_bend = 0.0f;
    } else {
        if (vars->jump_time < 0.4f) {
            progress = ratio(vars->jump_time, 0.4f);
            target_bend = (1.0f - progress) * 8.0f;
            target_bend = smaller(2.5f, target_bend);
        } else {
            progress = ratio(vars->jump_time - 0.4f, 0.6f);
            lerp_float_pal(0.0f, -2.0f, progress);
            target_bend = -(progress * 8.0f);
            target_bend = larger(target_bend, -2.0f);
        }
    }
    bend_step = target_bend - vars->bend;
    if (bend_step > 0.0f) {
        if (bend_step <= 0.020000001f) {
            vars->bend = target_bend;
        } else {
            vars->bend += larger(bend_step * 0.19414532f, 0.020000001f);
        }
    } else {
        if (bend_step >= -0.020000001f) {
            vars->bend = target_bend;
        } else {
            vars->bend += fmin_asm(bend_step * 0.052982014f, -0.020000001f);
        }
    }
    {
        f32 bend = vars->bend;
        f32 angle = bend * -0.12f;
        f32 half = angle * 0.5f;
        vu0_q word, count, last;
        s32 state;

        word = vu0_held_angle(half);
        lift(&vars->body_offset, bend * 1024.0f);
        vu0_vf15 = word;
        vu0_turn_axis_held(vars->joints[0].turn, 1, state, count);
        vu0_turn_axis_held(vars->joints[1].turn, 1, state, count);
        /* FAKEMATCH: the second set of $vf15 leaves no code (jump2 drops it), but the angle's word stays in $a0 until here, so
         * the first three counts are in $a1, and the vectors of turns 2 and 3 live one instruction longer than the others.
         * The scratch of turn 3 is the count of turn 4: a variable set twice gets its register after the scratches ($a0). */
        vu0_vf15 = word;
        vu0_turn_axis_held_by(vars->joints[2].turn, 1, state, last, count);
        vu0_turn_axis_held(vars->joints[3].turn, 1, state, last);
    }
}
