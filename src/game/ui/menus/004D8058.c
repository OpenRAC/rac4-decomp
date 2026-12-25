#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } E12;
extern E12 D_31FF90[];

/* Selection-sorts the leaderboard entries by amount, highest first, and returns the position
   where the last entry (the player) ends up. */
s32 func_004D8058(void) {
    E12 best;
    E12 tmp;
    s32 player_rank;
    s32 j;
    s32 best_index;
    s32 i;

    player_rank = 0xC;
    for (i = 0; i < 0xC; i++) {
        best_index = i;
        best = D_31FF90[i];
        for (j = i; j < 0xD; j++) {
            if (D_31FF90[j].f4 > best.f4) {
                best = D_31FF90[j];
                best_index = j;
            }
        }
        if (i != best_index) {
            tmp = D_31FF90[i];
            D_31FF90[i] = D_31FF90[best_index];
            D_31FF90[best_index] = tmp;
        }
        if (best_index == player_rank) {
            player_rank = i;
        }
    }
    return player_rank;
}
