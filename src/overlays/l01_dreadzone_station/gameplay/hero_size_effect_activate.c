#include "common.h"
#include "names/levels.h"
/* Sets the byte at +5 of the moby's variables; probably turns the hero size effect on. */
void hero_size_effect_activate(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 5) = 1;
}
