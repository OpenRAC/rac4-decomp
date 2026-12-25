#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a guber event of type 2, otherwise 0. */
s32 func_L01_00426D88(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
