#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* Address-only markers: retail reaches both through $gp. */
s32 timed_kill_objective_status_interface = 0;
s32 timed_kill_objective_target_interface = 0;

/* Returns a moby class's function table for a selector: selector 17 gives `timed_kill_objective_status_interface` (size 12),
   18 gives `timed_kill_objective_target_interface` (size 8); the size is stored in *a2. Returns 0 for any other selector. From rac3-decomp's func_L04_00313D88. */
void *timed_kill_objective_get_interface(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 17:
        *arg2 = 12;
        return &timed_kill_objective_status_interface;
    case 18:
        *arg2 = 8;
        return &timed_kill_objective_target_interface;
    default:
        return 0;
    }
}
