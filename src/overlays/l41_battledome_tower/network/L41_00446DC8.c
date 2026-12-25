#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a pending network event of kind 2. */
s32 func_L41_00446DC8(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
