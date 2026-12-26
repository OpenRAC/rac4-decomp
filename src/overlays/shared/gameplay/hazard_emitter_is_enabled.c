#include "common.h"
#include "names/levels.h"

typedef struct HazardEmitterVars {
    char pad0[0x5AA];
    u8 disabled;
} HazardEmitterVars;

typedef struct Outer {
    char pad0[0xAC];
    HazardEmitterVars *inner;
} Outer;

/* Returns whether the byte at pvars+0x5AA is clear, that is the emitter is not disabled. */
s32 hazard_emitter_is_enabled(Outer *moby) {
    return moby->inner->disabled == 0;
}
