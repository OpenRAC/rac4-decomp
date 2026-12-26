#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { vu0_q pos; u8 p10[0x460]; } Camera;
typedef struct { u8 p0[0x40]; vu0_q f40; u8 p50[0x100 - 0x50]; s32 state, state_type; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } Hero;
typedef struct { u8 p0[0xC0]; s32 collision_mask; } Track;
extern Camera cameras[];
extern s32 current_level;
extern s32 D_00221118[2];
extern s32 D_00221128[2];
extern s32 D_00221138[2];

static __inline__ s32 below(f32 a, f32 b) { return a < b; }
static __inline__ s32 in_box(Hero *h) {
    vu0_q p = h->f40;
    s32 r = 0;

    if (vec_x(p) > 485.7f && vec_x(p) < 570.7f) {
        if (vec_y(p) > 250.0f && vec_y(p) < 334.5f) {
            r = 1;
        }
    }
    return r;
}
// Sets a player's camera collision masks from the hero state and the level.
void camera_update_collision_masks(s32 player) {
    Camera *camera = &cameras[player];
    Hero *hero = (Hero *)((u8 *)camera + 0x150);
    Track *track = (Track *)((u8 *)camera + 0x60);
    s32 mask;

    D_00221128[player] = 0x1004;
    if ((u32)(hero->state_type - 0x11) < 2 || hero->state == 0x72) {
        D_00221128[player] = 0x1024;
    }
    if (hero->state_type != 0x11 && (u8)below(hero->f118, vu0_lane_z(camera->pos))) {
        D_00221128[player] = 0x1004;
    }
    if (current_level == 6) {
        if ((u8)in_box(hero)) {
            D_00221128[player] = 0x1024;
        }
    }
    mask = D_00221128[player];
    D_00221128[player] = mask | 0x80;
    D_00221138[player] = mask;
    D_00221118[player] = 0x10A4;
    if (hero->b12E != 0) {
        track->collision_mask = 0x100;
        D_00221118[player] = 0x11A4;
    } else if (hero->b12F != 0) {
        track->collision_mask = 0xB00;
        D_00221118[player] = 0x1BA4;
    } else if (hero->b130 != 0) {
        track->collision_mask = 0x300;
        D_00221118[player] = 0x13A4;
    } else if (hero->b131 != 0) {
        track->collision_mask = 0xD00;
        D_00221118[player] = 0x1DA4;
    } else if (hero->b132 != 0) {
        D_00221118[player] = 0x10A4;
        track->collision_mask = 0;
    } else {
        D_00221118[player] = track->collision_mask | 0x10A4;
    }
}
