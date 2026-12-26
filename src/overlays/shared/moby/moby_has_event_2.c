#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a guber event of type 2, otherwise 0. */
s32 moby_has_event_2(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
