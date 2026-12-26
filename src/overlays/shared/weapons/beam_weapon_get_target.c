#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E6560();

/* Returns the target stored in slot index of the list at vars+0x20 if the test on it returns
   zero (probably it is still valid), else 0. */
s32 beam_weapon_get_target(u8 *moby, s32 index) {
    s32 target = 0;
    u8 *targets = *(u8 **)(moby + 0xAC) + 0x20;
    s32 *slot = (s32 *)(targets + index * 4);
    if (func_L00_005E6560(*slot) == 0) {
        target = *slot;
    }
    return target;
}
