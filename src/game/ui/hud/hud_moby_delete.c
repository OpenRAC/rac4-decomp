#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void moby_delete(s32);
extern s32 hud_moby_state_short[];

/* Deletes the moby in HUD slot index, if any, and empties the slot. */
void hud_moby_delete(s32 index) {
    s32 *slot = &hud_moby_state_short[index];
    if (*slot != 0) {
        moby_delete(*slot);
        *slot = 0;
    }
}
