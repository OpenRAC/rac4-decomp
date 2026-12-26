#include "common.h"
#include "names/levels.h"

/* Returns 1 while the running byte at pvars +0x28 is set. */
s32 repeat_spawner_is_running(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x28) != 0;
}
