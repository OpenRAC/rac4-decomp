#include "common.h"

// Set pvar+0xC to 1 when it is not 1 already.

typedef struct ToggleVars {
    char _p0[0xC];
    u8 on;
} ToggleVars;

typedef struct ToggleMoby {
    char _p0[0xAC];
    ToggleVars *vars;
} ToggleMoby;

void func_L05_003E1F88(ToggleMoby *moby) {
    ToggleVars *vars = moby->vars;

    if (vars->on != 1) {
        vars->on = 1;
    }
}
