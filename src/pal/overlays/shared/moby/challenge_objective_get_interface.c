#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 challenge_objective_goal_interface = 0;
s32 D_00221CA8 = 0;
s32 challenge_objective_status_interface = 0;

/* PAL: from rac3-decomp's func_L01_003506E0 */
void *challenge_objective_get_interface(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 0:
        *arg2 = 4;
        return &challenge_objective_goal_interface;
    case 0x13:
        *arg2 = 0xC;
        return &D_00221CA8;
    case 0x11:
        *arg2 = 0xC;
        return &challenge_objective_status_interface;
    default:
        return 0;
    }
}
