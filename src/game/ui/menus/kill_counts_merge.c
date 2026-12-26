#include "common.h"
#include "names/game.h"
typedef struct {
    s32 key;
    s32 count;
    s32 is_listed;
} KillCountEntry;
/* Looks for the last entries with the two keys; when both exist, adds the count of the first key
   to the second and hides the first. */
void kill_counts_merge(KillCountEntry *entries, s32 from_key, s32 into_key, s32 count)
{
    s32 from = -1;
    s32 into = -1;
    s32 i;
    for (i = 0; i < count; i++) {
        s32 value = entries[i].key;
        if (value == from_key)
            from = i;
        if (value == into_key)
            into = i;
    }
    if (from >= 0 && into >= 0) {
        entries[into].count += entries[from].count;
        entries[from].is_listed = 0;
    }
}
