#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the item stand has a type 1 event (taken by a player) still pending. */
s32 item_stand_event_pending_taken(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
