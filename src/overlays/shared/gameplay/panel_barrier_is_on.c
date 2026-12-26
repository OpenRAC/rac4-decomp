#include "common.h"
#include "names/levels.h"

/* Returns 1 when the barrier is switched on. */
s32 panel_barrier_is_on(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 0x12) == 1;
}
