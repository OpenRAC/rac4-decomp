#include "common.h"
#include "names/levels.h"

/* Sets the pvar flag at +0x283. */
void shield_beam_turret_encounter_setup(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x283) = 0x1;
}
