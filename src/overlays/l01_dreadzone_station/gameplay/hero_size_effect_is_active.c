#include "common.h"
#include "names/levels.h"

/* Returns whether the byte at +5 of the moby's variables is set; probably the active flag of the
   hero size effect. */
s32 hero_size_effect_is_active(void *moby) {
    return *(u8*)(*(u32*)((u8*)moby + 0xAC) + 5) != 0;
}
