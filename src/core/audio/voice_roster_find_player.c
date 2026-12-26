#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 voice_roster_count = 0;
s32 *voice_roster_ids = 0;

/* Returns the index of the first entry of the table at `voice_roster_ids` (count `voice_roster_count`) equal to arg0, or -1. */
s32 voice_roster_find_player(s32 arg0) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < voice_roster_count; i++) {
        if (arg0 == voice_roster_ids[i]) {
            result = i;
            break;
        }
    }
    return result;
}
