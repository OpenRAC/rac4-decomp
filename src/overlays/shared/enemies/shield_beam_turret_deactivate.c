/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 spawn_link_clear();
s32 moby_set_state_level(s32, s32, s32);
s32 moby_unit_disable(s32);

/* Runs two shared cleanup steps on the moby and switches it to state 9. */
void shield_beam_turret_deactivate(s32 moby) {
    spawn_link_clear();
    moby_unit_disable(moby);
    moby_set_state_level(moby, 9, -1);
}
