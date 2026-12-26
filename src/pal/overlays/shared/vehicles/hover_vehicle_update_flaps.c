/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
} Status;

typedef struct {
    u8 pad0[0x2D0];
    Status *vehicle;
    u8 pad2D4[0x64];
    f32 lean;
    f32 bend;
    u8 pad340[0x370];
    vu0_q left_flap_turn;
    u8 pad6C0[0x30];
    vu0_q bend_turn;
} Vars;

typedef struct {
    u8 pad0[0x74];
    u16 flags;
    u8 pad76[0xAC - 0x76];
    Vars *pvars;
} Moby;

extern s32 is_multiplayer[2];

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Makes the quaternion of a turn by angle about the axis with the given number. */
static __inline__ void axis_turn(vu0_q *out, s32 axis, f32 angle) {
    s32 vf15;

    *out = vu0_turn_axis(axis, angle, vf15);
}

/* Leans and bends the moby's upper body to the pose its status asks for, and marks the moby while it leans or bends. */
void hover_vehicle_update_flaps(Moby *moby) {
    Vars *vars = moby->pvars;
    f32 lean = -0.43633232f;
    f32 bend = 0.5235988f;

    if (vars->vehicle->f2B8) {
        lean = 0.0f;
        bend = 0.17453292f;
    }
    if (vars->vehicle->f2BC || (vars->vehicle->f2B8 && !is_multiplayer[0] && !is_multiplayer[1])) {
        bend = 0.0f;
        if (!vars->vehicle->f2B8) {
            lean = -0.17453292f;
        }
    }
    if (vars->lean != lean) {
        f32 delta = lean - vars->lean;
        f32 step;

        if (delta > 0.0f) {
            step = MAX(delta * 0.052982014f, 0.010471976f);
            if (step > delta) {
                vars->lean = lean;
            } else {
                vars->lean += step;
            }
        } else {
            step = MIN(delta * 0.034792762f, -0.010471976f);
            if (step < delta) {
                vars->lean = lean;
            } else {
                vars->lean += step;
            }
        }
        axis_turn(&vars->left_flap_turn, 1, vars->lean);
    }
    if (vars->bend != bend) {
        f32 delta = bend - vars->bend;
        f32 step;

        if (delta > 0.0f) {
            step = MIN(delta * 0.06414335f, 0.015707964f);
            if (step > delta) {
                vars->bend = bend;
            } else {
                vars->bend += step;
            }
        } else {
            step = MAX(delta * 0.049302645f, -0.015707964f);
            if (step < delta) {
                vars->bend = bend;
            } else {
                vars->bend += step;
            }
        }
        axis_turn(&vars->bend_turn, 1, vars->bend);
    }
    if (fabsf(vars->lean) < 0.000017453292f) {
        moby->flags &= 0xFFFC;
    } else {
        moby->flags |= 3;
    }
    if (fabsf(vars->bend) < 0.000017453292f) {
        moby->flags &= 0xFFF3;
    } else {
        moby->flags |= 0xC;
    }
}
