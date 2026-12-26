/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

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
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x2663 - 0xBC];
    u8 weapons_disabled;
    u8 pad2664[0x266D - 0x2664];
    u8 is_local;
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
    vu0_q saved_position;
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
} HoverbikeVars;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x470 - 0x20];
} View;

extern View view_cameras[];
typedef struct {
    s32 value;
} Setting;

extern Setting D_0021EE54;
s32 hoverbike_start_ride_volume = 0x1C2;
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void func_00474368(Moby *, s32, s32);
extern void sound_set_volume(s32, s32);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);

/* Starts the ride of the player on an object: moves his view there and keeps where he stands. */
void hoverbike_start_ride(Moby *moby, HoverbikeVars *vars)
{
    Hero *hero = vars->vehicle->hero;

    if (hero != 0 && hero->is_local != 0) {
        vars->view = hero->methods->index(hero);
        if (moby->state == 1) {
            camera_scripted_start(vars->view, view_cameras[vars->view].position, &view_cameras[vars->view].rotation, 4, 0, 0);
        } else {
            camera_scripted_start(vars->view, view_cameras[vars->view].position, &view_cameras[vars->view].rotation, 3, 25, 0);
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
    vars->saved_position = hero->position;
    vars->f214 = hero->yaw;
    if (D_0021EE54.value == 1) {
        vars->f1F8 = 1.0f;
        sound_set_volume(sound_play_moby_pal(2, 0, moby), hoverbike_start_ride_volume);
        func_00474368(moby, 4, -1);
    } else {
        if (hero != 0) {
            hero->weapons_disabled = 1;
        }
        vars->f1F8 = 0.0f;
        func_00474368(moby, 3, -1);
    }
}
