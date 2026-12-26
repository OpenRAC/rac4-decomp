/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 types[6];
    f32 sprite_size;
    f32 wide_half_width;
    f32 point_half_width;
    u8 pad24[0x5C - 0x24];
} ShotKind;

typedef struct {
    vu0_q velocity;
    vu0_q impact;
    u8 pad20[0x10];
    f32 length;
    u8 pad34[0x4A - 0x34];
    u8 landed;
    u8 kind;
} ShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 f32;
    u8 pad34[0xAC - 0x34];
    ShotVars *pvars;
} Moby;

extern ShotKind shot_layer_kinds[];
extern vu0_q camera_position;
extern u8 draw_camera;
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);
extern void shot_draw(ShotVars *, ShotKind *, vu0_q, vu0_q);
extern void shot_draw_wide_trail(ShotVars *, ShotKind *, vu0_q, vu0_q, vu0_q);
extern void shot_draw_pointed_trail(ShotVars *, ShotKind *, vu0_q, vu0_q, vu0_q);

#define MAXF(a, b) ((a) > (b) ? (a) : (b))

/* While the shot's ray from the moby hits something, spawn each of the three effects its kind lists. */
void shot_draw_layers(Moby *moby) {
    ShotVars *shot = moby->pvars;
    ShotKind *kind;
    vu0_q direction;
    vu0_q side;
    vu0_q at;
    f32 radius;
    s32 i;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && shot != 0) {
        kind = &shot_layer_kinds[shot->kind];
        radius = MAXF(MAXF(kind->point_half_width, kind->wide_half_width), kind->sprite_size) + 0.25f;
        if (shot->landed != 0) {
            direction = shot->impact;
            direction = vu0_sub_xyz(direction, moby->position);
            at = moby->position;
        } else {
            direction = vu0_resize_copy(shot->velocity, shot->length);
            at = moby->position;
        }
        at = vu0_add_xyz(at, direction);
        if (camera_test_segment_in_view(&draw_camera, at, moby->position, moby->f32, radius) != -1) {
            side = moby->position;
            side = vu0_sub_xyz(side, camera_position);
            side = vu0_cross_xyz(side, direction, side);
            for (i = 0; i < 3; i++) {
                switch (kind->types[i]) {
                case 1:
                    shot_draw(shot, kind, moby->position, direction);
                    break;
                case 2:
                    shot_draw_wide_trail(shot, kind, moby->position, direction, side);
                    break;
                case 3:
                    shot_draw_pointed_trail(shot, kind, moby->position, direction, side);
                    break;
                }
            }
        }
    }
}
