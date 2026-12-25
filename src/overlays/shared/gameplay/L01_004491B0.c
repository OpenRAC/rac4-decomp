/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    Class *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u16 f36;
    u8 pad38[0x98 - 0x38];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    void *vars;
} Moby;

typedef struct {
    u8 pad0[0x58];
    u8 f58;
    u8 pad59[0xE0 - 0x59];
    u8 fE0;
    u8 padE1[0xE4 - 0xE1];
    s32 fE4;
    s32 fE8;
    u8 padEC[0xF0 - 0xEC];
    s16 fF0;
    s16 fF2;
    f32 fF4;
    f32 fF8;
    u8 padFC[0x100 - 0xFC];
    Moby *f100;
    u8 f104;
    u8 f105;
    u8 f106;
    u8 pad107[0x10C - 0x107];
    s32 f10C;
    u8 pad110[0x124 - 0x110];
    s32 f124;
    u8 pad128[0x13A - 0x128];
    s16 f13A;
    u8 pad13C[0x140 - 0x13C];
    vu0_q f140;
    u8 pad150[0x160 - 0x150];
    vu0_q f160;
} Vars;

extern s32 current_level;
extern s32 current_mission;
extern Moby *moby_spawn(s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_0047B9B8(Moby *, Moby *);
extern void func_L01_00449C08(Moby *);

/* Sets the object up at its height above the ground, with its child object when it has one. Returns 0 when it is already in use. */
s32 func_L01_004491B0(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->f20 != 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    if (vars->f124 == 0) {
        vars->fF0 = vars->f13A != -1 ? 5 : 0;
    } else {
        vars->fF0 = vars->f124;
    }
    if ((current_level == 15 || current_level == 35) && current_mission == 3) {
        moby->position = vu0_set_z(moby->position, vu0_lit_x(500.5f));
        vars->fF4 = 500.5f;
        vars->fF8 = 500.0f;
    } else {
        vars->fF4 = vu0_lane_z(moby->position);
        vars->fF8 = collision_ground_height(moby->position, 0, moby, 0.5f, 64.0f);
    }
    vars->f140 = moby->position;
    vars->f160 = moby->position;
    switch (vars->fF0) {
        case 1:
        case 2:
            moby->position = vu0_set_z(moby->position, vu0_load_x(vars->fF8));
            break;
        case 3:
            moby->position = vu0_set_z(moby->position, vu0_float_x(vars->fF8 - 3.0f));
            break;
    }
    if (vars->f58 == 0) {
        vars->f58 = 1;
    }
    if (vars->f10C != 0) {
        vars->f100 = moby_spawn(0x20F0, 0x170);
        if (vars->f100 != NULL) {
            Vars *child = vars->f100->vars;
            func_0047B9B8(vars->f100, moby);
            vars->f100->f34 |= 1;
            vars->f100->f31 = 0;
            child->f104 = 1;
            vars->f100->f98 = vars->f100->f24->f10;
            func_L01_00449C08(vars->f100);
        }
    }
    vars->fE8 = 4;
    vars->f106 = 0;
    vars->fE4 = 0;
    vars->fE0 = 0;
    vars->f105 = 0;
    moby->f36 |= 0x10;
    moby_set_state(moby, 1, -1);
    return 1;
}
