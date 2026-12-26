#include "common.h"
#include "names/levels.h"

// Call `ship_start_path`(moby) when pvar+0x3B0 is set and the moby is in state 1.

typedef struct Type2 {
    char _p0[0x3B0];
    s32 path_requested;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *vars;
} Type1;

extern void ship_start_path(Type1 *arg0);

void ship_start_path_if_requested(Type1 *moby) {
    if (moby->vars->path_requested != 0 && moby->state == 1) {
        ship_start_path(moby);
    }
}
