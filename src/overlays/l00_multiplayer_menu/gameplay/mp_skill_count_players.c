#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0[20];
    s32 player_count;
    u8 pad54[0x10];
} TeamResult;

typedef struct {
    u8 pad0[0x28];
    TeamResult f28[10];
    u8 pad410[0xA0];
    s32 f4B0[10];
} MatchResults;

extern MatchResults match_results_short;

/* Adds up the players and the nonempty teams, finds the first flagged slot and that slot's
   position within its team. */
void mp_skill_count_players(s32 *player_count, s32 *team_count, s32 *local_slot, s32 *member_index) {
    s32 i;
    s32 j;
    s32 none;
    i = 0;
    none = -1;
    do {
        if (match_results_short.f4B0[i] != 0 && *local_slot == none) {
            *local_slot = i;
        }
        if (match_results_short.f28[i].player_count > 0) {
            *player_count += match_results_short.f28[i].player_count;
            *team_count += 1;
        }
        i += 1;
    } while (i < 10);

    i = 0;
    do {
        j = 0;
        while (j < match_results_short.f28[i].player_count) {
            if (match_results_short.f28[i].f0[j] == *local_slot) {
                *member_index = j;
                break;
            }
            j += 1;
        }
        i += 1;
    } while (i < 10);
}
