#include "common.h"
#include "names/levels.h"

/* Sets the pvar byte at 0x48B to 1. */
void exploder_encounter_setup(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
