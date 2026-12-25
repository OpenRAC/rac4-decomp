/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*index)(Hero *);
} HeroMethods;

typedef struct {
    vu0_q position;
    vu0_q rotation;
} Seat;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[8];
    f32 fB8;
    u8 padBC[0x2663 - 0xBC];
    u8 f2663;
    u8 pad2664[0x266D - 0x2664];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    Seat *seat;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xC0 - 0x21];
    vu0_q axis;
    u8 padD0[0x20];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 pad0[0x2B8];
    Hero *hero;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x180 - 0x174];
    vu0_q f180;
    vu0_q offset;
    vu0_q rotation;
    u8 pad1B0[0x1CD - 0x1B0];
    u8 view;
    u8 pad1CE[0x1F8 - 0x1CE];
    f32 f1F8;
    s32 f1FC;
    u8 f200;
    u8 pad201[0x214 - 0x201];
    f32 f214;
    f32 f218;
    f32 f21C;
} Vars;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x470 - 0x20];
} View;

extern View D_0022CE00[];
typedef struct {
    s32 value;
} Setting;

extern Setting D_0021E6F4;
s32 D_002221B0 = 0x1C2;
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_set_state(Moby *, s32, s32);
extern void func_L00_0066D6B0(s32, s32);
extern void func_L01_00520A98(s32, vu0_q, vu0_q *, s32, s32, s32);

/* Starts the ride of the player on an object: moves his view there and keeps where he stands. */
void func_L02_004C4D88(Moby *moby, Vars *vars)
{
    Hero *hero = vars->vehicle->hero;

    if (hero != 0 && hero->f266D != 0) {
        vars->view = hero->methods->index(hero);
        if (moby->state == 1) {
            func_L01_00520A98(vars->view, D_0022CE00[vars->view].position, &D_0022CE00[vars->view].rotation, 4, 0, 0);
        } else {
            func_L01_00520A98(vars->view, D_0022CE00[vars->view].position, &D_0022CE00[vars->view].rotation, 3, 30, 0);
        }
        vars->offset = vu0_sub_xyz(hero->seat->position, moby->position);
        vars->rotation = hero->seat->rotation;
    } else {
        vu0_q up[1];

        vars->view = 0x7F;
        up[0] = vu0_rotated_axis();
        vars->offset = vu0_add_xyz(vu0_scale_xyz(moby->axis, vu0_const_x(0xC0ACCCCD)), vu0_scale_xyz(up[0], vu0_const_x(0x40533333)));
        vars->rotation = moby->rotation;
    }
    vars->f200 = 0;
    vars->f1FC = 0;
    vars->f218 = 1.0f;
    vars->f21C = 1.0f;
    vars->f180 = hero->fA0;
    vars->f214 = hero->fB8;
    if (D_0021E6F4.value == 1) {
        vars->f1F8 = 1.0f;
        func_L00_0066D6B0(sound_play_moby(2, 0, moby), D_002221B0);
        moby_set_state(moby, 4, -1);
    } else {
        if (hero != 0) {
            hero->f2663 = 1;
        }
        vars->f1F8 = 0.0f;
        moby_set_state(moby, 3, -1);
    }
}
