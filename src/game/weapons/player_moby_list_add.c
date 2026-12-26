#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 player_moby_lists_short[];

/* Stores a moby in the first empty slot of a player's four-entry moby list; does nothing when
   the list is full. */
void player_moby_list_add(s32 moby, s32 player) {
    s32 *slot;
    s32 i;

    slot = &player_moby_lists_short[player * 4];
    for (i = 0; i < 4; i++) {
        if (*slot == 0) {
            *slot = moby;
            return;
        }
        slot += 1;
    }
}
