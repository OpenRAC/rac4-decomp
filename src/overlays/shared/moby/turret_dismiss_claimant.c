#include "common.h"
#include "names/levels.h"

typedef struct TurretVars {
    char pad[0x144];
    int claimant;
} TurretVars;

typedef struct TurretMoby {
    char pad[0x20];
    unsigned char state;
    char pad2[0xAC - 0x21];
    TurretVars *vars;
} TurretMoby;

extern void func_00568B98(TurretMoby *o, unsigned char state, int type);

/* When the given hero holds the claim and the state is 3 or 6, sets state 7 and returns 1. */
int turret_dismiss_claimant(TurretMoby *moby, int hero) {
    TurretVars *vars = moby->vars;
    unsigned char state;

    if (vars->claimant != hero) {
        return 0;
    }
    state = moby->state;
    if (state == 3 || state == 6) {
        func_00568B98(moby, 7, -1);
        return 1;
    }
    return 0;
}
