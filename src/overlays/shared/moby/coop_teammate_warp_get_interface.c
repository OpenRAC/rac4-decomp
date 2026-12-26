#include "common.h"
#include "names/levels.h"

extern void coop_teammate_warp_rejects_point(void);
void *D_00221AC8[2] = {(void *)coop_teammate_warp_rejects_point, NULL};

/* For selector 21, returns a table holding one callback and stores 4 as the count; otherwise
   returns 0. */
s32 coop_teammate_warp_get_interface(s32 unused, s32 selector, u32 *count) {
    if (selector == 21) {
        *count = 4;
        return (u32)D_00221AC8;
    }
    return 0;
}
