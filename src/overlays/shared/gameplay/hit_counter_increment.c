#include "common.h"
#include "names/levels.h"

// Increment the pvar counter +0x4 while +0x8 is set.

typedef struct HitCounterVars {
    s32 limit;
    s32 count;
    u8 enabled;
} HitCounterVars;

typedef struct Moby {
    char _p0[0xAC];
    HitCounterVars *vars;
} Moby;

/* Adds one to the counter while its enable byte is set. */
void hit_counter_increment(Moby *moby) {
    HitCounterVars *vars = moby->vars;

    if (vars->enabled != 0) {
        vars->count++;
    }
}
