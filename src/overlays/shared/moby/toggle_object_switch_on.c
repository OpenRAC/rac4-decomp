#include "common.h"
#include "names/levels.h"

// Set pvar+0xC to 1 when it is not 1 already.

typedef struct ToggleVars {
    char _p0[0xC];
    u8 on;
} ToggleVars;

typedef struct ToggleMoby {
    char _p0[0xAC];
    ToggleVars *vars;
} ToggleMoby;

void toggle_object_switch_on(ToggleMoby *moby) {
    ToggleVars *vars = moby->vars;

    if (vars->on != 1) {
        vars->on = 1;
    }
}
