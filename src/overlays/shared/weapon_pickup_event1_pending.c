#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find(void *, s32, s32);

// Return whether `moby_guber_event_find`(object, 1, 0) is nonzero.
s32 weapon_pickup_event1_pending(void *object) {
    return moby_guber_event_find(object, 1, 0) != 0;
}
