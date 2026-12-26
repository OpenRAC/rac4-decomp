#include "common.h"
#include "names/level_13.h"
#include "names/levels.h"

s32 moby_array = 0;

/* Sets the triggered bit on the mobys linked at pvars+0/4/8/0xC, one step per call as counted at
   +0x67 (the third step does two). */
void moby_trigger_links_step(void *moby) {
    s32 *links;
    s32 idx;
    u8 step;

    links = *(s32 **)((char *)moby + 0xAC);
    step = *(u8 *)((char *)moby + 0x67);

    switch (step) {
    case 0:
        idx = links[0];
        break;
    case 1:
        idx = links[1];
        break;
    case 2:
        idx = links[2];
        if (idx >= 0) {
            *(u8 *)((idx << 8) + moby_array + 0xBE) |= 4;
        }
        idx = links[3];
        break;
    default:
        goto out;
    }

    if (idx >= 0) {
        *(u8 *)((idx << 8) + moby_array + 0xBE) |= 4;
    }

out:
    *(u8 *)((char *)moby + 0x67) = *(u8 *)((char *)moby + 0x67) + 1;
}
