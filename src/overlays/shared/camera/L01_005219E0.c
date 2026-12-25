/* cflags: @divpad -mvu0-use-vf0-vf3 -fno-cse-follow-jumps */
#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xC0 - 0x21];
    vu0_q fC0;
} Moby;

typedef struct {
    vu0_q rows[3];
} Axes;

typedef struct {
    Axes f0;
    vu0_q f30;
} Pose;

typedef struct {
    u8 pad0[0xF0];
    Moby *fF0;
    u8 padF4[0xC];
    s32 f100;
    u8 pad104[0x34];
    Moby *f138;
    f32 f13C;
} Hero;

typedef struct {
    u8 pad0[0x54];
    Pose *f54;
    u8 pad58[0x150 - 0x58];
    Hero f150;
    u8 pad290[0x2B0 - 0x290];
    s16 f2B0;
    u8 pad2B2;
    u8 f2B3;
    u8 pad2B4[0x334 - 0x2B4];
    s32 f334;
    u8 pad338[0x470 - 0x338];
} Player;

typedef struct {
    f32 f0, f4, f8, fC;
} Turn;

typedef struct {
    vu0_q f0;
    f32 f10, f14;
    s32 f18;
    s16 f1C, f1E;
    u8 pad20[0x10];
    Turn f30;
} Spring;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    s32 f40;
    Moby *f44;
    f32 f48, f4C;
    u8 pad50[8];
    f32 f58, f5C;
} Swing;

typedef struct {
    f32 f0, f4;
    u8 pad8[8];
    f32 f10, f14;
} Follow;

typedef struct {
    f32 f0;
    s32 f4;
    Moby *f8;
} Anchor;

typedef struct {
    Spring f0;
    Swing f40;
    Follow fA0;
    Anchor fB8;
} Vars;

typedef struct {
    Axes f0;
    vu0_q f30, f40;
    u8 pad50[0x20];
    Vars *f70;
    u8 pad74[0xA];
    s16 f7E;
    u8 pad80[0x14];
    s32 f94;
} Camera;

extern Player cameras[];
extern f32 math_atan2(f32, f32);

/* Points a vector along an angle on the ground plane; w stays as it is. */
static __inline__ void set_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Starts the camera of a swing: spring and follow settings, the place and axes of the player's current
   camera, and a heading along the swing or towards the object that the player hangs from. */
void func_L01_005219E0(Camera *camera) {
    Player *player = &cameras[camera->f94];
    Vars *vars = camera->f70;
    Swing *swing = &vars->f40;
    Hero *hero = &player->f150;
    Vars *last;
    Vars *state;
    Anchor *anchor;
    Follow *follow;
    Spring *spring;
    Turn *turn;

    swing->f4C = 1.5f;
    swing->f48 = 0.20943952f;
    swing->f58 = 0.0017453292f;
    swing->f5C = -0.004363323f;
    swing->f40 = 0;
    swing->f44 = hero->fF0;
    follow = &camera->f70->fA0;
    follow->f0 = 6.0f;
    follow->f4 = 0.5f;
    follow->f10 = 2.0f;
    follow->f14 = 0.05f;
    spring = &camera->f70->f0;
    spring->f10 = 0.01f;
    spring->f14 = 0.3f;
    qzero_r(&spring->f0);
    spring->f18 = 0;
    spring->f1C = 0;
    spring->f1E = 120;
    state = camera->f70;
    turn = &state->f0.f30;
    turn->f4 = 0.02f;
    turn->f8 = 0.2f;
    turn->fC = 0;
    state->f0.f30.f0 = 0;
    last = camera->f70;
    anchor = &last->fB8;
    anchor->f4 = 0;
    camera->f30 = player->f54->f30;
    camera->f0 = player->f54->f0;
    camera->f40 = camera->f0.rows[0];
    camera->f7E = 0;
    if ((u32)(hero->f100 - 0x2B) < 2) {
        last->fB8.f0 = hero->f13C;
        anchor->f8 = hero->f138;
        set_direction(&swing->f30, last->fB8.f0);
    } else {
        Moby *target = hero->f138;

if (target == NULL || target->f20 == 0xFE || target->f20 == 0xFD) {
            swing->f30 = hero->fF0->fC0;
        } else {
            swing->f30 = vu0_sub_xyz(target->f10, camera->f30);
        }

        swing->f30 = vu0_set_z(swing->f30, vu0_const_x(0));
        swing->f30 = vu0_set_w(swing->f30, vu0_w_bits(0));
        vu0_normalize(&swing->f30);
        anchor->f0 = math_atan2(vec_x(swing->f30), vec_y(swing->f30));
        anchor->f8 = hero->f138;
    }
    player->f2B3 = 2;
    player->f2B0 = 1;
    { Player *p = cameras; p[camera->f94].f334 = 60; }
}
