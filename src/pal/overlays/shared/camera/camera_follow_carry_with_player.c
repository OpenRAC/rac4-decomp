/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    f32 height;
    u8 pad1C[0xA0];
    s16 kind;
} Platform;

typedef struct {
    u8 pad00[0x30];
    vu0_q up;
    u8 pad40[0x40];
    vu0_q direction;
    u8 pad90[0x14];
    f32 speed;
    u8 padA8[0x48];
} Track;

typedef struct {
    u8 pad00[0xF8];
    Platform *platform;
    u8 padFC[4];
    s32 state;
    u8 pad104[0x20];
    s16 busy;
    u8 pad126[0x1EE];
} Info;

typedef struct {
    u8 pad00[0x60];
    Track track;
    Info info;
    s32 ticks;
    u8 pad468[8];
} Player;

typedef struct {
    vu0_q point;
    vu0_q lift;
    u8 pad20[0x10];
    vu0_q f30;
    u8 pad40[0x20];
    vu0_q f60;
    u8 pad70[0x40];
    vu0_q fB0;
    u8 padC0[0x58];
    Platform *platform;
    f32 height;
} CameraLookPoint;

typedef struct {
    vu0_q point;
    s16 f10;
    u8 pad12[0x4E];
    CameraLookPoint vertical;
    u8 pad180[0x80];
    f32 f200;
} CameraFollowData;

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x30];
    CameraFollowData *follow;
    u8 pad74[0x20];
    s32 player;
} Camera;

extern Player mp_players_pal[];
extern s32 D_0021EEA8;

/* The x lane of the three-lane dot product; the sum stays on the stack. */
static __inline__ f32 dot3(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Whether the move rises less than the platform. */
static __inline__ s32 below(vu0_q move, f32 rise) {
    u8 is = vec_z(move) < rise;
    return is;
}

/* Carries the camera along with the platform the player stands on and with the player's own move. */
void camera_follow_carry_with_player(Camera *camera, vu0_q move) {
    Player *player = &mp_players_pal[camera->player];
    CameraFollowData *follow = camera->follow;
    CameraLookPoint *vertical = &follow->vertical;
    Info *info = &player->info;
    Track *track = &player->track;
    Platform *platform = info->platform;

    if (platform && !D_0021EEA8 && !info->busy) {
        if (platform == vertical->platform) {
            f32 rise = vertical->height;

            rise = vu0_load_f(&platform->height) - rise;
            if (rise > 0.0f) {
                u8 is = below(move, rise);

                if (is) {
                    move = vu0_set_z(move, vu0_float_x(rise));
                }
            }
        } else {
            vertical->platform = platform;
        }
        vertical->height = info->platform->height;
    } else {
        vertical->platform = 0;
    }
    camera->position = vu0_add_xyz(move, camera->position);
    vertical->f60 = vu0_add_xyz(move, vertical->f60);
    vertical->point = vu0_add_xyz(move, vertical->point);
    vertical->fB0 = vu0_add_xyz(move, vertical->fB0);
    vertical->f30 = vu0_add_xyz(move, vertical->f30);
    follow->point = vu0_add_xyz(move, follow->point);
    {
        vu0_q along = vu0_scale_xyz(track->up, vu0_float_x(dot3(move, track->up)));

        vertical->lift = vu0_add_xyz(vertical->lift, along);
    }
    if (!info->busy && (!info->platform || info->platform->kind != 0x22D || player->ticks >= 26)) {
        camera->follow->f200 = vec_w(move);
    }
    if ((u32)(info->state - 11) < 2) {
        vu0_q step;
        vu0_q along;
        CameraFollowData *there = camera->follow;

        there->f10 = 0;
        step = vu0_scale_xyz(track->direction, vu0_load_x(track->speed));
        along = vu0_scale_xyz(track->up, vu0_float_x(dot3(track->up, move)));
        move = vu0_sub_xyz(move, along);
        step = vu0_sub_xyz(step, move);
        camera->position = vu0_add_xyz(step, camera->position);
        vertical->f60 = vu0_add_xyz(step, vertical->f60);
        vertical->point = vu0_add_xyz(step, vertical->point);
        vertical->fB0 = vu0_add_xyz(step, vertical->fB0);
        there->point = vu0_add_xyz(step, there->point);
    }
}
