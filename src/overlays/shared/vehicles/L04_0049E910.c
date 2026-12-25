#include "common.h"

// True when pvar+0x2D0 points at an object whose +0x2B8 is set.

typedef struct Vehicle {
    char _p0[0x2B8];
    s32 driver;
} Vehicle;

typedef struct WalkerVars {
    char _p0[0x2D0];
    Vehicle *vehicle;
} WalkerVars;

typedef struct WalkerMoby {
    char _p0[0xAC];
    WalkerVars *vars;
} WalkerMoby;

s32 func_L04_0049E910(WalkerMoby *arg0) {
    return arg0->vars->vehicle->driver != 0;
}
