/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q forward;
} Ground;

typedef struct {
    u8 pad00[0xF0];
    Ground *ground;
    u8 padF4[0x8];
    s32 state;
} Hero;

typedef struct {
    u8 pad000[0x90];
    vu0_q up;
    u8 pad0A0[0x150 - 0xA0];
    Hero hero;
    u8 pad250[0x2B0 - 0x250];
    s16 turning;
    u8 pad2B2;
    u8 x2B3;
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 x2C8;
    f32 x2CC;
    f32 x2D0;
    u8 pad2D4[4];
    f32 x2D8;
    f32 x2DC;
    u8 pad2E0[0x470 - 0x2E0];
} Entry;

typedef struct {
    vu0_q direction;
    u8 pad10[0x7E - 0x10];
    s16 mode;
    u8 pad80[0x94 - 0x80];
    s32 player;
} Camera;

extern Entry mp_players[];
extern f32 fast_asin(f32);

static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ void settle(Camera *camera, Entry *entry) {
    entry->x2B3 = 0;
    camera->mode = 2;
    mp_players[camera->player].x2DC = 0.25f;
    mp_players[camera->player].x2CC = 0.25f;
    mp_players[camera->player].x2D8 = 0.018f;
    mp_players[camera->player].x2C8 = 0.018f;
    entry->x2D0 = 0.5f;
}

/* Ends the camera's turn once it looks along with the ground piece that the player stands on. */
void func_L00_00591B50(Camera *camera) {
    Entry *entry = &mp_players[camera->player];
    Hero *hero = &entry->hero;
    vu0_q up;
    vu0_q direction;
    vu0_q forward;
    f32 length;

    if (hero->state == 0x51 || hero->state == 4) {
        return;
    }
    if (entry->turning == 0) {
        settle(camera, entry);
        return;
    }
    up = entry->up;
    direction = camera->direction;
    direction = vu0_sub_xyz(direction, vu0_scale_xyz(up, vu0_float_x(dot_xyz(up, direction))));
    up = vu0_scale_xyz(up, vu0_float_x(dot_xyz(up, hero->ground->forward)));
    forward = vu0_sub_xyz(hero->ground->forward, up);
    length = length_xyz(forward);
    if (length != 0.0f) {
        length *= length_xyz(direction);
    }
    if (length != 0.0f) {
        if (1.5707964f - fast_asin(dot_xyz(forward, direction) / length) >= 1.3962634f) {
            entry->turning = 0;
            camera->mode = 4;
            return;
        }
    }
    settle(camera, entry);
}
