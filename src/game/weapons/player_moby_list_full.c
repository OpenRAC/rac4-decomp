#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int player_moby_lists_short[];

/* Checks if one of four words at arg0's entry in `player_moby_lists_short` is zero. */
int player_moby_list_full(int arg0) {
    int *ptr;
    int i;

    ptr = (int *)&player_moby_lists_short + arg0 * 4;
    for (i = 0; i < 4; i++) {
        if (*ptr == 0) {
            return 0;
        }
        ptr++;
    }
    return 1;
}
