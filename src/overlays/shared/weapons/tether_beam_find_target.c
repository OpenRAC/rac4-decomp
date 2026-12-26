#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005A38F8(u128 *, u128 *, s32, u8 *, s32);
extern u8 *coll_hit_moby_short[];

// Finds an object for a slot: the cached one, or a looked-up one; returns it if it matches the slot id.
u8 *tether_beam_find_target(u8 *moby, u128 from, u128 to) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *found = 0;
    u8 *cached;

    if (*(s32 *)(vars + 0xC) != 0 && (cached = *(u8 **)(vars + 4)) != 0) {
        found = cached;
    } else if (func_L00_005A38F8(&from, &to, 1, moby, 0)) {
        found = coll_hit_moby_short[0];
    }
    if (found != 0 && (vars[0x12] == 0 || *(s16 *)(found + 0xB2) == *(s16 *)(vars + 8))) {
        return found;
    }
    return 0;
}
