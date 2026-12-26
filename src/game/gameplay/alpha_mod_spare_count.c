#include "common.h"
#include "names/game.h"

/* Returns how many unfitted alpha mods of a kind (1 to 8) the inventory holds, or 0 for any
   other kind. */
u32 alpha_mod_spare_count(void *inventory,s32 mod) {
    s32 j=mod-1;
    if((u32)j >= 8) return 0;
    return *((u8*)inventory+j+0x21);
}
