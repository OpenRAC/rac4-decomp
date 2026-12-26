#include "common.h"
#include "names/levels.h"

// True when the pvar's +0xC equals 1.

typedef struct ToggleVars {
    char _p0[0xC];
    u8 on;
} ToggleVars;

typedef struct ToggleMoby {
    char _p0[0xAC];
    ToggleVars *vars;
} ToggleMoby;

s32 toggle_object_fast_is_switched_on(ToggleMoby *moby) {
    return moby->vars->on == 1;
}
