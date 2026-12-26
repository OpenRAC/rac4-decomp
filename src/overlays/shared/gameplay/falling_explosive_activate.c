#include "common.h"
#include "names/levels.h"

// On event 1, clear pvar+0xF0 and call func_004C6030(moby, 5).

typedef struct FallingExplosiveVars {
    char _p0[0xF0];
    s32 dormant;
} FallingExplosiveVars;

typedef struct Moby {
    char _p0[0xAC];
    FallingExplosiveVars *vars;
} Moby;

extern void func_004C6030(Moby *arg0, s32 arg1);

/* On message 1, clears the moby's dormant word and puts it in state 5. */
void falling_explosive_activate(Moby *moby, s32 message) {
    FallingExplosiveVars *vars = moby->vars;

    if (message == 1) {
        vars->dormant = 0;
        func_004C6030(moby, 5);
    }
}
