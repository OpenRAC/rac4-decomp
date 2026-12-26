/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x40];
    vu0_q f50;
    u8 pad60[0x70];
    f32 height;
    s32 fD4;
    f32 fD8;
    s32 fDC;
    s32 fE0;
    u8 fE4;
    u8 padE5[0x1];
    s16 fE6;
    u8 padE8[0xE];
    u8 fF6;
    u8 padF7[0x1];
    u8 blend_frames;
    u8 blend_rising;
    s16 fFA;
    f32 flat_gain;
    f32 flat_damping;
    f32 rise_gain;
    f32 rise_damping;
    s16 spring_frames;
    u8 f10E;
    u8 pad10F[0x1];
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
} CameraLookPoint;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    s32 swing_velocity;
    s32 tilt_velocity;
    s32 length_velocity;
    f32 distance;
    f32 height;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u8 pad40[0x4];
    s32 f44;
    f32 f48;
    u8 pad4C[0x4];
    s32 f50;
    f32 f54;
    f32 rest_distance;
} CameraArm;

typedef struct {
    vu0_q f0;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} CameraFollowHead;

typedef struct {
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
    f32 f38;
} CameraLookUpSpring;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} CameraLookStick;

typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    f32 distance;
    f32 fC;
    s32 f10;
} CameraApproach;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 shortening;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3A;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s16 f4C;
    s16 f4E;
} CameraSweep;

typedef struct {
    u8 pad00[0x2C8];
    f32 ground_height;
    u8 pad2CC[0xC];
    f32 f2D8;
    u8 pad2DC[0x470 - 0x2DC];
} Player;

typedef struct {
    s32 f0;
} Int;

typedef struct {
    u16 f0;
} Short;

typedef struct {
    f32 f0;
} Float;

typedef struct {
    vu0_q f0;
    u8 pad10[0x20];
    vu0_q position;
    vu0_q heading;
    u8 pad50[0x20];
    u8 *follow_data;
    u8 pad74[0x9];
    u8 takeover_mode;
    s16 exit_transition;
    u8 pad80[0x14];
    s32 player_index;
    s32 f98;
} Camera;

extern Player mp_players_pal[];
extern f32 camera_arm_blend[2];
extern f32 str_pw_v_pw_v_pw_v[2];
extern s32 D_L00_002221F8[2];
Int camera_look_held_frames = { 0 };
Int camera_look_input_counted = { 0 };
Int camera_look_spring_frames = { 0x5A };
Float D_L00_0022206C = { 0.015f };
Float camera_look_rise_gain = { 0.0125f };
Float camera_look_spring_damping = { 0.2f };

void camera_follow_reset_points(Camera *);
void camera_follow_snap_look_points(Camera *);
void camera_face_followed_object(s32, s32);

/* Sets up the follow camera of a player: puts every block of its data to the defaults, then
   keeps the current camera position or snaps the camera onto its arm. */
void camera_follow_init(Camera *camera) {
    vu0_q saved[3];
    vu0_q up, along, across;
    u8 *view;
    u8 *hero;
    u8 *follow, *base;
    CameraLookPoint *point;
    CameraArm *arm;
    CameraFollowHead *control;
    CameraLookUpSpring *look;
    CameraLookStick *stick;
    CameraApproach *approach;
    CameraSweep *sweep;
    s32 player = camera->player_index;

    view = (u8 *)&mp_players_pal[player];
    hero = view + 0x150;
    camera->f98 = 0;
    camera_look_held_frames.f0 = 0;
    camera_look_input_counted.f0 = 0;
    point = (CameraLookPoint *)(camera->follow_data + 0x60);
    point->f0 = *(vu0_q *)(view + 0x190);
    point->height = 1.5f;
    point->fE0 = *(s32 *)(hero + 0xF0);
    point->fE4 = 0;
    point->fE6 = 0;
    point->blend_frames = 0;
    point->blend_rising = 0;
    point->fF6 = 0;
    point->spring_frames = (camera_look_spring_frames.f0 * 5 + 2) / 6;
    point->f10E = 0;
    point->flat_gain = D_L00_0022206C.f0;
    point->flat_damping = camera_look_spring_damping.f0;
    point->rise_gain = camera_look_rise_gain.f0;
    point->rise_damping = camera_look_spring_damping.f0;
    point->fD4 = 0;
    point->fFA = 0;
    point->fDC = 0;
    point->fD8 = 0.005f;
    point->f110 = 0;
    point->f114 = 0;
    point->f118 = 0;
    point->f11C = 0;
    arm = (CameraArm *)(camera->follow_data + 0x180);
    arm->distance = 6.0f;
    arm->height = 2.0f;
    arm->f34 = 0;
    arm->f38 = 0;
    arm->length_velocity = 0;
    arm->swing_velocity = 0;
    arm->tilt_velocity = 0;
    arm->f3C = 0;
    arm->f3E = 0;
    arm->f44 = 0;
    arm->f50 = 0;
    arm->f48 = 0.003f;
    arm->f54 = 0.003f;
    arm->rest_distance = arm->distance;
    control = (CameraFollowHead *)camera->follow_data;
    control->f10 = 1;
    control->f12 = 0;
    control->f14 = 0;
    control->f16 = 0;
    camera_arm_blend[player] = 0.85f;
    follow = camera->follow_data;
    look = (CameraLookUpSpring *)(follow + 0x20);
    look->f0 = 0;
    look->f1C = 0.005f;
    look->f20 = 0.2f;
    look->f10 = 0;
    look->fC = 0;
    look->f2 = 0;
    look->f14 = 0;
    look->f18 = 0;
    look->f28 = 0;
    look->f2C = 0;
    look->f30 = 0;
    look->f38 = look->f34 = 0.00041887906f;
    stick = (CameraLookStick *)(camera->follow_data + 0x1E0);
    stick->f0 = 0;
    stick->f8 = 0;
    stick->f4 = 0;
    stick->fC = 0;
    stick->f10 = 0;
    stick->f14 = str_pw_v_pw_v_pw_v[player];
    stick->f18 = 0.5235988f;
    stick->f1C = 0;
    stick->f20 = 0;
    stick->f24 = 0;
    approach = (CameraApproach *)(camera->follow_data + 0x260);
    approach->f0 = 0;
    approach->f10 = 0;
    approach->f4 = 0;
    approach->f6 = 0;
    approach->distance = arm->distance;
    approach->fC = 6.0f;
    base = camera->follow_data;
    sweep = (CameraSweep *)(base + 0x210);
    sweep->f34 = 0x683;
    sweep->f44 = 0.1f;
    sweep->f3C = 1.0f;
    sweep->f40 = 8.0f;
    sweep->shortening = 0;
    sweep->f3A = 0;
    sweep->f36 = 0;
    sweep->f38 = 0;
    sweep->f48 = D_L00_002221F8[player];
    sweep->f4C = 0;
    sweep->f4E = 0;
    qzero(base + 0x220);
    if (camera->takeover_mode == 2) {
        camera_follow_reset_points(camera);
        camera->heading = camera->f0;
        if (*(s16 *)(*(u8 **)(view + 0x54) + 0x86) == 7 && *(s16 *)(hero + 0x120) == 0) {
            *(s16 *)(follow + 0x20) = 0;
        } else {
            look->f0 = 75;
            look->f24 = 0.013333334f;
        }
    } else {
        camera_follow_snap_look_points(camera);
        camera_face_followed_object(player, 1);
    }
    arm->f0 = vu0_sub_xyz(camera->position, point->f50);
    arm->f10 = arm->f0;
    control->f0 = camera->position;
    sweep->f20 = camera->position;
    up = *(vu0_q *)(hero + 0x80);
    along = vu0_sum_slot_xyz(vu0_mul(arm->f0, up), vu0_ones(), &saved[0]);
    saved[0] = along;
    along = vu0_scale_xyz(up, vu0_float_x(vu0_read_x(along)));
    across = vu0_sub_xyz(arm->f0, along);
    across = vu0_sum_xyz(vu0_mul(across, across), vu0_ones());
    across = vu0_sqrt(across, &saved[1]);
    sweep->shortening = arm->distance - vu0_read_x(across);
    if (sweep->shortening < -0.1f) {
        sweep->f3A = 1;
    }
    look->f8 = arm->height;
    look->f4 = point->height;
    camera->exit_transition = 0;
    if (*(u8 **)(view + 0x54) && *(s16 *)(*(u8 **)(view + 0x54) + 0x86) == 32) {
        ((Player *)((u8 *)mp_players_pal + camera->player_index * 0x470))->f2D8 = 0.075f;
        ((Player *)((u8 *)mp_players_pal + camera->player_index * 0x470))->ground_height = 0.075f;
    }
}
