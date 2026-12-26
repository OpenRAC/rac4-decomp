/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/flying_rider_find_path_entry.c, with the US names. */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 key;
    u8 pad14[0xC];
} Entry;

extern s32 level_rail_track_count_l05;
extern Entry *D_L05_002229F4;

/* Returns the entry whose key matches in a level table of 0x20-byte records, or null. */
Entry *flying_rider_find_path_entry(s32 key)
{
    s32 i = 0;
    if (i < level_rail_track_count_l05) {
        Entry *entry = D_L05_002229F4;
        do {
            if (entry->key == key)
                return entry;
            entry++;
        } while (++i < level_rail_track_count_l05);
    }
    return NULL;
}
