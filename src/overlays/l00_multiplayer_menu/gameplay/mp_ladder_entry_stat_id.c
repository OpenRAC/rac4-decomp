/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/gameplay/mp_ladder_entry_stat_id.c, with the US names. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    void (*f4)(void *, void *);
    s32 f8;
} LadderStatCategory;

extern s32 mp_ladder_category_entry_counts[];
extern LadderStatCategory *mp_ladder_category_entries[];

/* Returns the first word of an entry of a category table, or 0 if the category or index is out
   of range. */
s32 mp_ladder_entry_stat_id(u32 category, s32 index)
{
    if (category < 9) {
        s32 count = mp_ladder_category_entry_counts[category];
        LadderStatCategory *entries = mp_ladder_category_entries[category];

        if (index < count) {
            return entries[index].f0;
        }
    }
    return 0;
}
