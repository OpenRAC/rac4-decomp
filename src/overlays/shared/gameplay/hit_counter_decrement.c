#include "common.h"
#include "names/levels.h"

// Decrement the pvar counter +0x4 (not below 0) while +0x8 is set.

typedef struct HitCounterVars {
    s32 limit;
    s32 count;
    u8 enabled;
} HitCounterVars;

typedef struct Moby {
    char _p0[0xAC];
    HitCounterVars *vars;
} Moby;

/* Takes one from the counter, not below zero, while its enable byte is set. */
void hit_counter_decrement(Moby *moby) {
    HitCounterVars *vars = moby->vars;
    s32 count;

    if (vars->enabled != 0) {
        count = vars->count - 1;
        if (count < 0) {
            count = 0;
        }
        vars->count = count;
    }
}
