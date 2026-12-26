#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern s32 moby_set_state_level(s32, s32, s32);
extern s32 moby_list;

/* Puts each of the six child mobys listed at pvars+0x10 into state 1. */
void moby_reset_six_children(u8 *moby) {
    s32 *child_index = (s32 *)(*(u8 **)(moby + 0xAC) + 0x10);
    s32 i;

    for (i = 5; i >= 0; i--) {
        moby_set_state_level(moby_list + (*child_index << 8), 1, -1);
        child_index++;
    }
}
