#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the team barrier has a pending network event of kind 0. */
s32 func_L41_004490C8(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
