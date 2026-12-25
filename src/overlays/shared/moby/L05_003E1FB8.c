#include "common.h"

// Clears pvar+0xC when it is set.

typedef struct ToggleVars {
    char _p0[0xC];
    u8 on;
} ToggleVars;

typedef struct ToggleMoby {
    char _p0[0xAC];
    ToggleVars *vars;
} ToggleMoby;

void func_L05_003E1FB8(ToggleMoby *moby) {
    ToggleVars *vars = moby->vars;

    if (vars->on != 0) {
        vars->on = 0;
    }
}
