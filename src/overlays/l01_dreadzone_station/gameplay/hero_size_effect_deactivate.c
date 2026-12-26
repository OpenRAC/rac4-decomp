#include "common.h"
#include "names/levels.h"

/* Clears the byte at +5 of the moby's variables; probably turns the hero size effect off. */
void hero_size_effect_deactivate(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0x5) = 0;
}
