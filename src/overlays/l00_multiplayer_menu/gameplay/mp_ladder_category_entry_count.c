/* cflags: -O2 -G8 -Wuninitialized */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/gameplay/mp_ladder_category_entry_count.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_ladder_category_entry_counts[];

/* Read a table entry only when the unsigned index is in range. */
s32 mp_ladder_category_entry_count(u32 index)
{
    if (index < 9) {
        return mp_ladder_category_entry_counts[index];
    }
    return 0;
}
