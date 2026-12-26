/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 game_frame_count;
#include "pal/player_slots.h"

// After the first 50 frames (`game_frame_count`), keeps in vars+0x6C the highest +0x2E20 seen for each
// of the 10 players of `hero_pointers`, and returns 0 as soon as a player's current value is below its
// highest, otherwise 1. `no_damage_objective_is_failed` is the same with the results swapped. Built with
// -ffast-math for retail's max.s.
s32 no_damage_objective_is_complete(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 *best;
    u8 *p;
    s32 i;

    if (game_frame_count < 50) {
        return 1;
    }
    best = (f32 *)(vars + 0x6C);
    for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
        if (p != NULL) {
            best[i] = MAX(*(f32 *)(p + 0x2E20), best[i]);
            if (*(f32 *)(p + 0x2E20) < best[i]) {
                return 0;
            }
        }
    }
    return 1;
}
