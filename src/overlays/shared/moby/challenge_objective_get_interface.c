/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
s32 challenge_objective_goal_interface;
s32 challenge_objective_activation_interface[2];
s32 challenge_objective_status_interface[2];
/* Returns one of this class's data blocks and writes its size: selector 0 gives 4 bytes, 19 and
   17 give 12, anything else returns 0. */
void *challenge_objective_get_interface(void *arg0, s32 selector, s32 *size) {
    switch (selector) {
    case 0: *size = 4; return &challenge_objective_goal_interface;
    case 19: *size = 12; return challenge_objective_activation_interface;
    case 17: *size = 12; return challenge_objective_status_interface;
    default: return 0;
    }
}
