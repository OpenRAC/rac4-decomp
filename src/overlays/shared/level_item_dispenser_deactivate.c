#include "common.h"
#include "names/levels.h"

extern void moby_change_state_level(s32, s32, s32);
/* Puts the moby in state 3. */
void level_item_dispenser_deactivate(s32 moby) {
    moby_change_state_level(moby, 3, -1);
}
