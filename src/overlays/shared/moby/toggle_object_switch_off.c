#include "common.h"
#include "names/levels.h"

// Clears pvar+0xC when it is set.

typedef struct ToggleVars {
    char _p0[0xC];
    u8 on;
} ToggleVars;

typedef struct ToggleMoby {
    char _p0[0xAC];
    ToggleVars *vars;
} ToggleMoby;

void toggle_object_switch_off(ToggleMoby *moby) {
    ToggleVars *vars = moby->vars;

    if (vars->on != 0) {
        vars->on = 0;
    }
}
