#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a pending network event of type 0. */
s32 func_L41_003D9D70(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
