#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern s32 area_contains_any_player(s32 arg0);

/* Picks a random matching slot among 16 and stores its index. The mode at pvars+0x84 limits the
   choice by `area_contains_any_player`'s answer for each slot, falling back to any used slot when none
   match. Returns 0 only if nothing is chosen. */
s32 moby_picker_pick_random(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 mode = *(s16 *)(vars + 0x84);
    s32 match_count = 0;
    s32 used_count = 0;
    s32 i;
    s32 pick;
    u8 *q;
    q = vars;
    for (i = 15; i >= 0; i--, q += 8) {
        if (*(s32 *)q == -1) continue;
        used_count++;
        if (mode == 0 || (mode == -1 && area_contains_any_player(*(s32 *)(q + 4)) == 0) ||
            (mode == 1 && area_contains_any_player(*(s32 *)(q + 4)) != 0))
            match_count++;
    }
    if (used_count == 0) return 0;
    if (match_count == 0) {
        match_count = used_count;
        mode = 0;
    }
    pick = func_L00_005E60D0(0, match_count - 1);
    for (i = 0; i < 16; i++) {
        if (*(s32 *)(vars + i * 8) == -1 || (mode == -1 && area_contains_any_player(*(s32 *)(vars + i * 8 + 4)) != 0) ||
            (mode == 1 && area_contains_any_player(*(s32 *)(vars + i * 8 + 4)) == 0))
            continue;
        if (pick <= 0) {
            *(s16 *)(vars + 0x86) = i;
            return 1;
        }
        pick--;
    }
    return 0;
}
