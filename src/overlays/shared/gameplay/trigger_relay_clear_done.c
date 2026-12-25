#include "common.h"
#include "names/levels.h"

/* Clears the done flag at pvars +0x48. */
void trigger_relay_clear_done(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0xAC) + 0x48) = 0;
}
