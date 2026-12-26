#include "common.h"
#include "names/levels.h"

/* Returns 1 when the done flag at pvars +0x48 is set. */
s32 trigger_relay_is_done(void *moby) {
    return *(u32*)(*(u32*)((u8*)moby + 0xac) + 0x48) != 0;
}
