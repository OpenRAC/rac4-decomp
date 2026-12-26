#include "common.h"
#include "names/levels.h"
/* Returns 1 when the charge level at +4 of the moby's private data is at least 1. */
s32 charge_node_is_charged_l05(void *moby) {
    s32 charged;

    charged = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 4)) >= 1.0f)) {
        charged = 0;
    }
    return charged;
}
