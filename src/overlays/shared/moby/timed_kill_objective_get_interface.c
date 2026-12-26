#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 timed_kill_objective_status_interface = 0;
s32 timed_kill_objective_target_interface = 0;

/* Returns a moby class's function table for a selector: selector 17 gives `timed_kill_objective_status_interface` (size 12),
   18 gives `timed_kill_objective_target_interface` (size 8); the size is stored in *size. Returns 0 for any other selector. From rac3-decomp's func_L04_00313D88. */
s32 *timed_kill_objective_get_interface(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 17:
        *size = 12;
        return &timed_kill_objective_status_interface;
    case 18:
        *size = 8;
        return &timed_kill_objective_target_interface;
    }
    return 0;
}
