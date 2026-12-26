#include "common.h"
#include "names/levels.h"

/* Sets the byte at +0x48B of the moby data to 1. */
void roaming_attacker_join_encounter(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
