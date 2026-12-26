#include "common.h"
#include "names/levels.h"

/* Sets the flag byte at pvars +0x48B. */
void creature_23ff_encounter_setup(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x48b) = 0x1;
}
