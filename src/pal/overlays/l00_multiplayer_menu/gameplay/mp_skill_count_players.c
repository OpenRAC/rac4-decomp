#include "pal/l00_roster_001E0DF8.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Adds up the players and the nonempty teams, finds the first flagged slot and that slot's
   position within its team. */
void mp_skill_count_players(s32 *sum, s32 *occupied, s32 *id, s32 *found) {
    s32 i;
    s32 none;
    s32 j;

    i = 0;
    none = -1;
    do {
        if (match_results.f4B0[i] != 0 && *id == none) {
            *id = i;
        }
        if (match_results.slots[i].count > 0) {
            *sum += match_results.slots[i].count;
            *occupied += 1;
        }
        i += 1;
    } while (i < 10);
    i = 0;
    do {
        j = 0;
        while (j < match_results.slots[i].count) {
            if (match_results.slots[i].ids[j] == *id) {
                *found = j;
                break;
            }
            j += 1;
        }
        i += 1;
    } while (i < 10);
}
