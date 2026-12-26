#include "common.h"
#include "names/levels.h"

typedef struct WalkerVars {
    char pad0[0x40];
    u8 sunk;
} WalkerVars;

/* Returns whether the walker has been flagged as sunk. */
s32 walker_is_sunk(void *arg0, WalkerVars *vars) {
    return vars->sunk != 0;
}
