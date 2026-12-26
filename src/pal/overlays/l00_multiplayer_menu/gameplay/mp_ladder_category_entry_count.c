/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_ladder_category_entry_counts[];

/* Read a table entry only when the unsigned index is in range. */
s32 mp_ladder_category_entry_count(u32 index)
{
    if (index < 9) {
        return mp_ladder_category_entry_counts[index];
    }
    return 0;
}
