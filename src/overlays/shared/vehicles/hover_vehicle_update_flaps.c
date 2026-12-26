/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x2B8];
    s32 f2B8;
    s32 f2BC;
} Owner;

typedef struct {
    u8 pad000[0x2D0];
    Owner *vehicle;
    u8 pad2D4[0x338 - 0x2D4];
    f32 f338;
    f32 f33C;
    u8 pad340[0x6B0 - 0x340];
    vu0_q left_flap_turn;
    u8 pad6C0[0x6F0 - 0x6C0];
    vu0_q f6F0;
} Vars;

typedef struct {
    u8 pad00[0x74];
    u16 f74;
    u8 pad76[0xAC - 0x76];
    Vars *pvars;
} Moby;

extern s32 is_multiplayer;
extern s32 local_play_mode;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Opens and closes the two flaps of a moby: their angles go towards what its owner asks for, and flags say which are open. */
void hover_vehicle_update_flaps(Moby *moby) {
    Vars *vars = moby->pvars;
    f32 low = -0.43633232f;
    f32 high = 0.5235988f;
    s32 right = vars->vehicle->f2BC;
    s32 left = vars->vehicle->f2B8;
    f32 way;
    f32 step;

    if (left != 0) {
        low = 0.0f;
        high = 0.17453292f;
    }
    if (right != 0 || (left != 0 && is_multiplayer == 0 && local_play_mode == 0)) {
        high = 0.0f;
        if (left == 0) {
            low = -0.17453292f;
        }
    }
    if (vars->f338 != low) {
        way = low - vars->f338;
        if (way > 0.0f) {
            step = MAX(way * 0.075f, 0.008726647f);
            if (way < step) {
                vars->f338 = low;
            } else {
                vars->f338 += step;
            }
        } else {
            step = MIN(way * 0.05f, -0.008726647f);
            if (way > step) {
                vars->f338 = low;
            } else {
                vars->f338 += step;
            }
        }
        vars->left_flap_turn = vu0_axis_quat_of(1, vars->f338);
    }
    if (vars->f33C != high) {
        way = high - vars->f33C;
        if (way > 0.0f) {
            step = MIN(way * 0.09f, 0.013089971f);
            if (way < step) {
                vars->f33C = high;
            } else {
                vars->f33C += step;
            }
        } else {
            step = MAX(way * 0.07f, -0.013089971f);
            if (way > step) {
                vars->f33C = high;
            } else {
                vars->f33C += step;
            }
        }
        vars->f6F0 = vu0_axis_quat_of(1, vars->f33C);
    }
    if (fabs_asm(vars->f338) < 0.000017453292f) {
        moby->f74 &= ~3;
    } else {
        moby->f74 |= 3;
    }
    if (fabs_asm(vars->f33C) < 0.000017453292f) {
        moby->f74 &= ~0xC;
    } else {
        moby->f74 |= 0xC;
    }
}
