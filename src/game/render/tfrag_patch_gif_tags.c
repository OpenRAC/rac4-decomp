#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Applies indexed flag changes to each entry in the sentinel-terminated group table. */
typedef struct {
    u32 flags;
    char pad[0x1F];
    u8 index;
    char pad24[0xC];
    u32 other;
    char tail[0x1C];
} Entry;
typedef struct {
    Entry *entries;
    s32 count;
} Group;
typedef struct {
    s16 flags, other;
} Change;
extern Group tfrag_patch_groups[];
extern Change tfrag_texture_tbp_pairs[];
/* Patches the low 14 bits of two words in every terrain entry from a table indexed by the
   entry's texture byte; a zero value leaves the word as it is. */
void tfrag_patch_gif_tags(void)
{
    Group *group = tfrag_patch_groups;
    while (group->entries) {
        Entry *entry = group->entries;
        if (group->count > 0) {
            s32 count = group->count;
            do {
                Change *change = &tfrag_texture_tbp_pairs[entry->index];
                if (change->flags)
                    entry->flags = (entry->flags & 0xFFFFC000) | change->flags;
                if (change->other)
                    entry->other = (entry->other & 0xFFFFC000) | change->other;
                entry++;
                count--;
            } while (count != 0);
        }
        group++;
    }
}
