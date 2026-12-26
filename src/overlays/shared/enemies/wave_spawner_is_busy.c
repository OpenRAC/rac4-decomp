#include "common.h"
#include "names/levels.h"

/* Returns 1 when the byte at +0x108 of the moby's vars is nonzero; the wave spawner clears it
   when a wave ends. */
s32 wave_spawner_is_busy(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x108) != 0;
}
