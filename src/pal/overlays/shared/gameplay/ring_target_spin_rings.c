#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 ring_target_ring_settings[][3];

extern f32 angle_add_pal(f32, f32);
extern void moby_update_bounds(u8 *);

// For each part in the list at vars+0xE0 (count+1 entries, count at +0xF8), turns its two
// angles at +0xF8 and +0xF4 by the per-part speeds of the table `ring_target_ring_settings` (degrees per frame,
// 1/50 s), copies the moby's position to it and updates it with `moby_update_bounds`.
void ring_target_spin_rings(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;

    for (i = 0; i <= *(s16 *)(vars + 0xF8); i++) {
        u8 *part = ((u8 **)(vars + 0xE0))[i];

        *(f32 *)(part + 0xF8) = angle_add_pal(*(f32 *)(part + 0xF8), ring_target_ring_settings[i][1] * 0.017453292f * 0.020000001f);
        *(f32 *)(part + 0xF4) = angle_add_pal(*(f32 *)(part + 0xF4), ring_target_ring_settings[i][2] * 0.017453292f * 0.020000001f);
        *(u128 *)(part + 0x10) = *(u128 *)(moby + 0x10);
        moby_update_bounds(part);
    }
}
