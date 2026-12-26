/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Path Path;

typedef struct {
    u8 pad0[0xA0];
    vu0_q camera;
    u8 padB0[0x390];
    vu0_q position;
    u8 pad450[0x50];
    Path *path;
    s32 index;
    f32 distance;
    u8 pad4AC[0x18];
    s32 wrap;
    u8 pad4C8[0x25CC - 0x4C8];
    s32 state;
} Player;

typedef struct {
    u8 pad0[0x10];
    Path *path;
    u8 pad14[0xC];
} Entry;

typedef struct {
    u8 pad0[0xAC];
    s32 *vars;
} Moby;

s32 progress_mover_carry_mode = 0;
f32 D_L01_002222FC = 0.0f;
extern Entry *D_L01_00222CF4;
extern Player *D_L01_003660F8[];
extern s32 func_00496C10(Path *, vu0_q *, vu0_q *, s32 *, f32 *, f32, s32, f32, f32);

static __inline__ s32 is_below(f32 z, f32 limit) {
    return z < limit;
}

static __inline__ void raise_by(vu0_q *v, f32 *by) {
    *v = vu0_add_z(*v, vu0_load_x(*by));
}

/* Puts the players that ride an object at the height of the ground, in one of four ways. */
void progress_mover_carry_riders(Moby *moby, s32 index) {
    s32 *slot = moby->vars + index;
    Entry *entry = &D_L01_00222CF4[*slot];
    Player *player;
    vu0_q old;
    s32 i;
    s32 riding = 0x27;

    for (i = 0, player = D_L01_003660F8[0]; i < 10; i++, player = D_L01_003660F8[i]) {
        if (player != 0 && (player->state == riding || player->state == 0x2A) && player->path == entry->path) {
            old = player->position;
            func_00496C10(player->path, &player->camera, &player->position, &player->index, &player->distance, 999.0f, player->wrap, 2.0f, 2.5f);
            if (progress_mover_carry_mode == 1) {
                f32 z = vec_z(old);

                if ((u8)is_below(z, vu0_lane_z(player->position))) {
                    player->camera = vu0_add_z(player->camera, vu0_float_x(vu0_lane_z(player->position) - z + D_L01_002222FC));
                }
            }
            if (progress_mover_carry_mode == 2) {
                player->camera = vu0_set_z(player->camera, vu0_float_x(vu0_lane_z(player->position) + D_L01_002222FC));
            }
            if (progress_mover_carry_mode == 3) {
                player->camera = player->position;
                raise_by(&player->camera, &D_L01_002222FC);
            }
            if (progress_mover_carry_mode == 4) {
                player->camera = vu0_set_xy(player->camera, player->position);
            }
        }
    }
}
