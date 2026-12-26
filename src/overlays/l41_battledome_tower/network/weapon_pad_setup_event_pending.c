#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the moby has a pending network event of kind 1. */
s32 weapon_pad_setup_event_pending(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
