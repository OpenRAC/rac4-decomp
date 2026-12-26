#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { f32 value; } Tune;
typedef struct { s32 value; } TuneI;

extern f32 camera_spring_value(f32 *, f32, f32, f32, f32, f32);
Tune D_00221F7C = {0.0f};
Tune camera_look_rise_gain = {0.0f};
Tune camera_look_spring_damping = {0.0f};
TuneI camera_look_spring_frames = {0};
extern f32 str_pw_v_pw_v_pw_v[2];
extern s32 D_002220F8[2];
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_follow_set_look_spring(s32, f32, f32);
typedef struct {
    s16 x0;
    s16 x2;
    u8 pad_4[0x1C - 0x4];
    f32 gain;                  /* 0x1C */
    f32 damping;               /* 0x20 */
    u8 pad_24[4];
    f32 value;                 /* 0x28 */
    f32 target;                /* 0x2C */
    f32 velocity;              /* 0x30 */
    f32 x34;
    f32 x38;
} CameraLookUpSpring;
typedef struct {
    u8 pad_0[0xD0];
    f32 height;                /* 0xD0 */
    f32 height_target;         /* 0xD4 */
    f32 height_gain;           /* 0xD8 */
    f32 height_velocity;       /* 0xDC */
    u8 pad_E0[0xF9 - 0xE0];
    u8 xF9;
    s16 height_set;            /* 0xFA */
    u8 pad_FC[0x104 - 0xFC];
    f32 spring_gain;           /* 0x104 */
    f32 spring_damping;        /* 0x108 */
    s16 spring_frames;         /* 0x10C */
} CameraLookPoint;
typedef struct {
    u8 pad_0[0x2C];
    f32 distance;              /* 0x2C */
    f32 height;                /* 0x30 */
    u8 pad_34[0x3C - 0x34];
    s16 distance_set;          /* 0x3C */
    s16 height_set;            /* 0x3E */
    f32 distance_target;       /* 0x40 */
    f32 distance_velocity;     /* 0x44 */
    f32 distance_gain;         /* 0x48 */
    f32 height_target;         /* 0x4C */
    f32 height_velocity;       /* 0x50 */
    f32 height_gain;           /* 0x54 */
    f32 rest_distance;         /* 0x58 */
} Springs;
typedef struct {
    u8 pad_0[0x10];
    s32 x10;
    f32 x14;
    u8 pad_18[4];
    f32 x1C;
    f32 x20;
    f32 x24;
} CameraLookStick;
typedef struct {
    u8 pad_0[0x3C];
    f32 radius_scale;
    f32 x40;
    f32 radius_step;
    s32 collision_mask;
    u8 pad_4C[2];
    s16 x4E;
} CameraSweep;
typedef struct {
    u8 pad_0[6];
    s16 blocked;
    u8 pad_8[4];
    f32 far_distance;          /* 0xC */
} CameraApproach;
typedef struct {
    u8 pad_0[0x10];
    s16 x10;
    u8 pad_12[0x20 - 0x12];
    CameraLookUpSpring view;          /* 0x20 */
    u8 pad_5C[0x60 - 0x5C];
    CameraLookPoint look;          /* 0x60 */
    u8 pad_170[0x180 - 0x170];
    Springs springs;    /* 0x180 */
    u8 pad_1DC[0x1E0 - 0x1DC];
    CameraLookStick stick;        /* 0x1E0 */
    u8 pad_208[0x210 - 0x208];
    CameraSweep steer;        /* 0x210 */
    CameraApproach approach;  /* 0x260 */
} CameraFollowData;
typedef struct {
    u8 pad_0[0x70];
    CameraFollowData *follow;     /* 0x70 */
    u8 pad_74[0x94 - 0x74];
    s32 player;                /* 0x94 */
} Update;
typedef struct {
    u8 pad_0[0x70];
    CameraFollowData *follow;     /* 0x70 */
    u8 pad_74[0xB0 - 0x74];
} Slot;
extern u8 D_0022E010[];

/* Updates the follow camera: springs its distance, height and look height to their targets and resets the overrides of this frame. */
void camera_follow_update_springs(Update *update) {
    CameraLookStick *stick = &update->follow->stick;
    CameraFollowData *follow;
    Springs *springs;
    CameraLookPoint *look;
    CameraFollowData *rest;
    CameraLookPoint *rest_look;
    Springs *rest_springs;
    CameraLookUpSpring *view;
    CameraSweep *steer;
    CameraApproach *approach;

    /* the virtual stick */
    stick->x14 = str_pw_v_pw_v_pw_v[update->player];
    stick->x1C = 0.0f;
    stick->x20 = 0.0f;
    stick->x10 = 0;
    stick->x24 = 0.0f;

    follow = update->follow;
    springs = &follow->springs;
    look = &follow->look;
    /* the follow camera at rest gives the targets nothing set this frame */
    rest = ((Slot *)(D_0022E010 + update->player * 0xB0))->follow;
    rest_springs = &rest->springs;
    rest_look = &rest->look;
    /* the distance: towards this frame's target if one was set, else the resting one */
    if (springs->distance_set != 0) {
        springs->distance = camera_spring_value(&follow->springs.distance_velocity, springs->distance,
            springs->distance_target, springs->distance_gain, 0.2f, stick->x1C);
    } else {
        springs->distance = camera_spring_value(&follow->springs.distance_velocity, springs->distance,
            rest_springs->distance, springs->distance_gain, 0.2f, stick->x1C);
    }
    /* the height */
    if (springs->height_set != 0) {
        springs->height = camera_spring_value(&springs->height_velocity, springs->height,
            springs->height_target, springs->height_gain, 0.2f, 0.0f);
    } else {
        springs->height = camera_spring_value(&springs->height_velocity, springs->height,
            rest_springs->height, springs->height_gain, 0.2f, 0.0f);
    }
    /* the look height */
    if (look->height_set != 0) {
        look->height = camera_spring_value(&look->height_velocity, look->height,
            look->height_target, look->height_gain, 0.2f, 0.0f);
    } else {
        look->height = camera_spring_value(&look->height_velocity, look->height,
            rest_look->height, look->height_gain, 0.2f, 0.0f);
    }
    springs->distance_set = 0;
    springs->height_set = 0;
    springs->distance_target = 0.0f;
    springs->height_target = 0.0f;
    springs->rest_distance = rest_springs->distance;
    look->height_set = 0;
    look->height_target = 0.0f;

    update->follow->x10 = 1;
    view = &update->follow->view;
    /* the look-up's spring */
    view->gain = 0.005f;
    view->damping = 0.2f;
    view->x2 = 0;
    if (view->target != 0.0f) {
        math_approach_accel(&view->value, &view->velocity, view->target, view->x34, view->x38, 1.0f);
    } else if (view->value != 0.0f) {
        math_approach_accel(&view->value, &view->velocity, 0.0f, view->x34, view->x38, 1.0f);
    }
    view->target = 0.0f;

    /* the look point's springs back to their defaults */
    camera_follow_set_look_spring(update->player, D_00221F7C.value, camera_look_spring_damping.value);
    look->spring_gain = camera_look_rise_gain.value;
    look->spring_damping = camera_look_spring_damping.value;
    look->xF9 = 0;
    look->spring_frames = camera_look_spring_frames.value;

    steer = &update->follow->steer;
    steer->radius_step = 0.1f;
    steer->radius_scale = 1.0f;
    steer->x40 = 8.0f;
    steer->collision_mask = D_002220F8[update->player];
    steer->x4E = 0;
    /* the approach's far distance, and its per-frame switch */
    approach = &update->follow->approach;
    approach->far_distance = 6.0f;
    approach->blocked = 0;
}
