/* cflags: @divpad -mvu0-use-vf0-vf3 -fno-cse-follow-jumps */
#include "common.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xC0 - 0x21];
    vu0_q fC0;
} Moby;

typedef struct {
    vu0_q rows[3];
} Axes;

typedef struct {
    Axes f0;
    vu0_q position;
} CameraPose;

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
    CameraPose *f54;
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
} SwingCameraTurn;

typedef struct {
    vu0_q f0;
    f32 f10, f14;
    s32 f18;
    s16 f1C, f1E;
    u8 pad20[0x10];
    SwingCameraTurn f30;
} SwingCameraSpring;

typedef struct {
    u8 pad0[0x30];
    vu0_q heading;
    s32 f40;
    Moby *hero_moby;
    f32 f48, f4C;
    u8 pad50[8];
    f32 f58, f5C;
} SwingCameraState;

typedef struct {
    f32 f0, f4;
    u8 pad8[8];
    f32 f10, f14;
} SwingCameraArm;

typedef struct {
    f32 heading_angle;
    s32 f4;
    Moby *target;
} SwingCameraAnchor;

typedef struct {
    SwingCameraSpring spring;
    SwingCameraState state;
    SwingCameraArm arm;
    SwingCameraAnchor anchor;
} SwingCameraData;

typedef struct {
    Axes f0;
    vu0_q position, heading;
    u8 pad50[0x20];
    SwingCameraData *follow_data;
    u8 pad74[0xA];
    s16 exit_transition;
    u8 pad80[0x14];
    s32 player_index;
} Camera;

extern Player cameras[];
extern f32 math_atan2_pal(f32, f32);

/* Points a vector along an angle on the ground plane; w stays as it is. */
static __inline__ void set_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Starts the camera of a swing: spring and follow settings, the place and axes of the player's current
   camera, and a heading along the swing or towards the object that the player hangs from. */
void camera_swing_init(Camera *camera) {
    Player *player = &cameras[camera->player_index];
    SwingCameraData *vars = camera->follow_data;
    SwingCameraState *swing = &vars->state;
    Hero *hero = &player->f150;
    SwingCameraData *last;
    SwingCameraData *state;
    SwingCameraAnchor *anchor;
    SwingCameraArm *follow;
    SwingCameraSpring *spring;
    SwingCameraTurn *turn;

    swing->f4C = 1.5f;
    swing->f48 = 0.20943952f;
    swing->f58 = 0.0017453292f;
    swing->f5C = -0.004363323f;
    swing->f40 = 0;
    swing->hero_moby = hero->fF0;
    follow = &camera->follow_data->arm;
    follow->f0 = 6.0f;
    follow->f4 = 0.5f;
    follow->f10 = 2.0f;
    follow->f14 = 0.05f;
    spring = &camera->follow_data->spring;
    spring->f10 = 0.01f;
    spring->f14 = 0.3f;
    qzero_r(&spring->f0);
    spring->f18 = 0;
    spring->f1C = 0;
    spring->f1E = 100;
    state = camera->follow_data;
    turn = &state->spring.f30;
    turn->f4 = 0.02f;
    turn->f8 = 0.2f;
    turn->fC = 0;
    state->spring.f30.f0 = 0;
    last = camera->follow_data;
    anchor = &last->anchor;
    anchor->f4 = 0;
    camera->position = player->f54->position;
    camera->f0 = player->f54->f0;
    camera->heading = camera->f0.rows[0];
    camera->exit_transition = 0;
    if ((u32)(hero->f100 - 0x2B) < 2) {
        last->anchor.heading_angle = hero->f13C;
        anchor->target = hero->f138;
        set_direction(&swing->heading, last->anchor.heading_angle);
    } else {
        Moby *target = hero->f138;

if (target == NULL || target->state == 0xFE || target->state == 0xFD) {
            swing->heading = hero->fF0->fC0;
        } else {
            swing->heading = vu0_sub_xyz(target->position, camera->position);
        }

        swing->heading = vu0_set_z(swing->heading, vu0_const_x(0));
        swing->heading = vu0_set_w(swing->heading, vu0_w_bits(0));
        vu0_normalize(&swing->heading);
        anchor->heading_angle = math_atan2_pal(vec_x(swing->heading), vec_y(swing->heading));
        anchor->target = hero->f138;
    }
    player->f2B3 = 2;
    player->f2B0 = 1;
    { Player *p = cameras; p[camera->player_index].f334 = 50; }
}
