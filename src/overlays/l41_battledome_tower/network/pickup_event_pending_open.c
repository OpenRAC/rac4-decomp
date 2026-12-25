#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the pickup has a type 0 event still pending. */
s32 pickup_event_pending_open(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
