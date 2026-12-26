#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 f0; s32 amount; s32 f8; } LeaderboardEntry;
extern LeaderboardEntry leaderboard_entries_short[];

/* Selection-sorts the leaderboard entries by amount, highest first, and returns the position
   where the last entry (the player) ends up. */
s32 leaderboard_sort(void) {
    LeaderboardEntry best;
    LeaderboardEntry tmp;
    s32 player_rank;
    s32 j;
    s32 best_index;
    s32 i;

    player_rank = 0xC;
    for (i = 0; i < 0xC; i++) {
        best_index = i;
        best = leaderboard_entries_short[i];
        for (j = i; j < 0xD; j++) {
            if (leaderboard_entries_short[j].amount > best.amount) {
                best = leaderboard_entries_short[j];
                best_index = j;
            }
        }
        if (i != best_index) {
            tmp = leaderboard_entries_short[i];
            leaderboard_entries_short[i] = leaderboard_entries_short[best_index];
            leaderboard_entries_short[best_index] = tmp;
        }
        if (best_index == player_rank) {
            player_rank = i;
        }
    }
    return player_rank;
}
