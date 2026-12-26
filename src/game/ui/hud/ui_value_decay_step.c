#include "common.h"
#include "names/game.h"

extern f32 ui_value_approach_quick(s32, s32);

// Returns 0 when `ui_value_approach_quick`(arg0, 0) is exactly 0.0f, otherwise 1.
s32 ui_value_decay_step(s32 arg0) {
    s32 var_v0;

    if (ui_value_approach_quick(arg0, 0) == 0.0f) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    return var_v0;
}
