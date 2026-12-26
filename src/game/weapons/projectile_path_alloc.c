#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct ProjectilePath {
    u128 gravity_direction;
    f32 f10;
    f32 f14;
    f32 f18;
    void *moby;
} ProjectilePath;

extern u128 gravity_get_direction(u128, s32, void *);
extern void *local_hero_get(s32);
extern s32 is_online_game;
extern ProjectilePath projectile_path_slots[];

/* Takes a free projectile path slot of 128 for a moby, storing three factors and the gravity
   direction at its position; returns the slot or -1. */
s32 projectile_path_alloc(void *moby, u128 *position, void *hero, f32 x, f32 y, f32 z) {
    ProjectilePath *path;
    s32 i;
    u128 v;

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    for (i = 0; i < 0x80; i++) {
        if (projectile_path_slots[i].moby == NULL) {
            if (position != NULL) {
                v = *position;
            } else {
                v = *(u128 *)((u8 *)moby + 0x10);
            }
            path = &projectile_path_slots[i];
            path->moby = moby;
            path->f10 = x;
            path->f14 = y;
            path->f18 = z;
            if (is_online_game == 0 && *(s16 *)((u8 *)hero + 0x2F8) != 0) {
                path->gravity_direction = *(u128 *)(*(u8 **)((u8 *)hero + 0x2EF0) + 0xE0);
            } else {
                path->gravity_direction = gravity_get_direction(v, 1, hero);
            }
            return i;
        }
    }
    return -1;
}
