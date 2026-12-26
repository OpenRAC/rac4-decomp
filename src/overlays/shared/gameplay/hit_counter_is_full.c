#include "common.h"
#include "names/levels.h"

// True when the pvar counter +0x4 has reached its limit +0x0.

typedef struct HitCounterVars {
    s32 limit;
    s32 count;
} HitCounterVars;

typedef struct Moby {
    char _p0[0xAC];
    HitCounterVars *vars;
} Moby;

/* Returns whether the count has reached the limit. */
s32 hit_counter_is_full(Moby *moby) {
    HitCounterVars *vars = moby->vars;

    return vars->limit <= vars->count;
}
