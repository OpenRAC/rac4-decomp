#include "common.h"
#include "names/levels.h"

/* Clears bit 1 of the moby flags at +0x34. */
void combat_bot_restore_from_pool(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
