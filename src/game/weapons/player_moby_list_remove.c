#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 player_moby_lists_short[];

/* Clears the first of four words at arg1's entry in `player_moby_lists_short` that equals arg0. */
s32 player_moby_list_remove(s32 arg0, s32 arg1) {
    s32 *ptr;
    s32 i;

    ptr = &player_moby_lists_short[arg1 * 4];
    i = 0;
    do {
        i++;
        if (*ptr != arg0) {
            ptr++;
        } else {
            *ptr = 0;
            return 1;
        }
    } while (i < 4);
    return 0;
}
