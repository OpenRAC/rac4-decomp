/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x54];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} Progress;

typedef struct {
    u8 f0[0xC];
    s32 fC;
    f32 f10;
    s32 f14;
    u8 pad18[8];
} Rate;

typedef struct {
    s16 f0;
    u8 mode;
    u8 new_mode;
    u8 pad4[0xC];
    Progress f10;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    Rate orbit;
    u8 pad90[0x20];
    vu0_q fB0;
    vu0_q fC0;
    vu0_q fD0;
} CameraTransition;

typedef struct {
    u8 pad0[0x50];
    Camera *camera;
    u8 pad54[0x1EC];
    Moby *f240;
    u8 pad244[0x6C];
    CameraTransition f2B0;
    u8 pad390[0xE0];
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern Player cameras[];
extern void matrix_to_quaternion(vu0_q *, Camera *);
extern void camera_get_orbit_angles(void *, vu0_q *, void *, vu0_q *, vu0_q *, vu0_q *);
extern void camera_blend_compute_orbit_angles(s32);
extern void camera_blend_convert_pose_to_orbit(s32);
extern void camera_blend_convert_pose_to_linear(s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Starts a camera's blend: a new one takes the camera's pose as the target of its mode, a running one that changes its mode converts the stored pose. */
void camera_blend_start(Camera *cam) {
    s32 index = cam->player_index;
    Player *player = &cameras[index];
    CameraTransition *blend = &player->f2B0;

    if (blend->f0 == 1) {
        if (blend->new_mode == 0) {
            player->f2B0.f50 = cam->position;
            matrix_to_quaternion(&player->f2B0.f60, cam);
        } else if (blend->new_mode == 2) {
            player->f2B0.fC0 = cam->position;
            matrix_to_quaternion(&player->f2B0.fD0, cam);
            camera_blend_compute_orbit_angles(index);
        } else {
            Vector side, up, front;

            side.q = unit_of(player->f240->axes[0]);
            up.q = unit_of(player->f240->axes[1]);
            front.q = unit_of(player->f240->axes[2]);
            camera_get_orbit_angles(&blend->orbit, &cam->position, &player->camera->position, &side.q, &up.q, &front.q);
            matrix_to_quaternion(&blend->fB0, cam);
            blend->fD0 = blend->fB0;
        }
    } else {
        if (blend->new_mode == 2) {
            camera_blend_convert_pose_to_orbit(index);
            camera_blend_compute_orbit_angles(index);
        } else if (blend->new_mode == 1) {
            camera_blend_convert_pose_to_orbit(index);
            player->f2B0.fB0 = player->f2B0.fD0;
        } else if (blend->new_mode == 0) {
            camera_blend_convert_pose_to_linear(index);
        }
    }
    blend->f0 = 3;
    blend->mode = blend->new_mode;
    if (blend->new_mode == 0) {
        Progress *progress = &blend->f10;

        progress->f10 = progress->f1C;
        progress->f14 = progress->f18;
        progress->f1C = 0.0f;
        blend->f40 = blend->f50;
        blend->f10.f0 = progress->fC;
        progress->fC = 0.0f;
        progress->f4 = progress->f8;
        blend->f30 = blend->f60;
    } else {
        Rate *rate = &blend->orbit;

        rate->f14++;
        rate->fC = (rate->f14 * 5 + 2) / 6;
        rate->f10 = 1.0f / rate->fC;
    }
}
