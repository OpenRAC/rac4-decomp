#include "common.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 key;
    u8 pad14[0xC];
} Entry;

extern s32 level_rail_track_count_l05;
extern Entry *D_L05_00222AF4;

/* Returns the entry whose key matches in a level table of 0x20-byte records, or null. */
Entry *flying_rider_find_path_entry(s32 key)
{
    s32 i = 0;
    if (i < level_rail_track_count_l05) {
        Entry *entry = D_L05_00222AF4;
        do {
            if (entry->key == key)
                return entry;
            entry++;
        } while (++i < level_rail_track_count_l05);
    }
    return NULL;
}
