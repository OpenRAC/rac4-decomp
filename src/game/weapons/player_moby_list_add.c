#include "common.h"
#include "names/game.h"

extern s32 D_3284A0[];

/* Stores a moby in the first empty slot of a player's four-entry moby list; does nothing when
   the list is full. */
void player_moby_list_add(s32 moby, s32 player) {
    s32 *slot;
    s32 i;

    slot = &D_3284A0[player * 4];
    for (i = 0; i < 4; i++) {
        if (*slot == 0) {
            *slot = moby;
            return;
        }
        slot += 1;
    }
}
