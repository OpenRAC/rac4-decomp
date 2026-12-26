#include "common.h"
#include "names/levels.h"

extern s32 linked_mobys_objective_collect(void *);
extern s32 challenge_check_result(void *);
extern s32 mission_moby_take_out_if_marked();
extern s32 moby_set_state_level(void *, s32, s32);

/* Update of a moby that, unless `mission_moby_take_out_if_marked` says to skip it, initializes itself in state 0
   and moves to state 2 once `challenge_check_result` reports true in state 1. */
void linked_mobys_objective_update(u8 *moby) {
    if (mission_moby_take_out_if_marked() == 0) {
        if (moby[0x20] == 0) {
            linked_mobys_objective_collect(moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            moby_set_state_level(moby, 2, -1);
        }
    }
}
