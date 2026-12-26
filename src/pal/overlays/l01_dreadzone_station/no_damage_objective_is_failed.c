/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 game_frame_count;
#include "pal/player_slots.h"

// The opposite of `no_damage_objective_is_complete`: 0 for the first 50 frames, 1 as soon as one of the 10
// players of `hero_pointers` has +0x2E20 below its highest value kept in vars+0x6C, otherwise 0.
// Built with -ffast-math for retail's max.s.
s32 no_damage_objective_is_failed(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 *best;
    u8 *p;
    s32 i;

    if (game_frame_count < 50) {
        return 0;
    }
    best = (f32 *)(vars + 0x6C);
    for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
        if (p != NULL) {
            best[i] = MAX(*(f32 *)(p + 0x2E20), best[i]);
            if (*(f32 *)(p + 0x2E20) < best[i]) {
                return 1;
            }
        }
    }
    return 0;
}
