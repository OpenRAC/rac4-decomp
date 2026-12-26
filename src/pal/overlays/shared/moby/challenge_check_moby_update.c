/* cflags:  */
#include "common.h"
#include "names/pal/levels.h"

extern s32 linked_mobys_objective_collect(void *);
extern s32 challenge_check_result(void *);
extern s32 mission_moby_take_out_if_marked(void *);
extern s32 func_00474368(void *, s32, s32);

/* Sets the moby up in state 0, and from state 1 moves to state 2 once `challenge_check_result` reports
   true; does nothing while `mission_moby_take_out_if_marked` is true. */
void challenge_check_moby_update(u8 *moby) {
    if (mission_moby_take_out_if_marked(moby) == 0) {
        if (moby[0x20] == 0) {
            linked_mobys_objective_collect(moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
    }
}
