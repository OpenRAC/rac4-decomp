/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 spawn_link_clear();
s32 moby_set_state_level(s32, s32, s32);
s32 moby_unit_disable(s32);

/* Calls `spawn_link_clear`, takes the moby's unit out of play with `moby_unit_disable` and puts the
   moby in state 1. */
void moby_unit_retire(s32 moby) {
    spawn_link_clear();
    moby_unit_disable(moby);
    moby_set_state_level(moby, 1, 0);
}
