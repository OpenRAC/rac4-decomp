#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the pickup has a type 1 event (taken by a player) still pending. */
s32 pickup_event_pending_player(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
