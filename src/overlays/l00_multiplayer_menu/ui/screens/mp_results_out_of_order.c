#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 winning_team;
    u8 pad20[0x4E0];
    s32 player_teams[10];
    u8 pad528[0x190];
    s16 f6B8[10];
    u8 pad6CC[0xF4];
    s32 player_scores[10];
} MatchResults;

typedef struct {
    u8 pad0[0x260];
    u8 names[10][16];
} MpResultsNames;

extern MatchResults match_results_short[];

/* Returns 1 when the second scoreboard slot should rank above the first: empty names go last,
   then the winning team's players, then the higher score, then fewer of the second count. */
s32 mp_results_out_of_order(MpResultsNames *menu, s32 first, s32 second) {
    s32 first_score;
    s32 second_score;
    if (libc_strlen(menu->names[first]) == 0 && libc_strlen(menu->names[second]) == 0) {
        return 0;
    }
    if (libc_strlen(menu->names[first]) == 0) {
        return 1;
    }
    if (libc_strlen(menu->names[second]) != 0) {
        if (match_results_short->f18 != 0 && match_results_short->winning_team != -1) {
            if (match_results_short->player_teams[first] != match_results_short->winning_team) {
                if (match_results_short->player_teams[second] == match_results_short->winning_team) {
                    return 1;
                }
            } else {
                if (match_results_short->player_teams[second] != match_results_short->player_teams[first]) {
                    return 0;
                }
            }
        }
        first_score = match_results_short->player_scores[first];
        second_score = match_results_short->player_scores[second];
        if (first_score < second_score) {
            return 1;
        }
        if (first_score != second_score) {
            return 0;
        }
        if (match_results_short->f6B8[first] > match_results_short->f6B8[second]) {
            return 1;
        }
    }
    return 0;
}
