#include "common.h"
#include "names/levels.h"

extern void moby_change_state_level(s32, s32, s32);
/* Puts the moby in state 2. */
void level_item_dispenser_activate(s32 moby) {
    moby_change_state_level(moby, 2, -1);
}
