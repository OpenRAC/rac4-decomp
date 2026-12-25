#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the flag has a type 0 event (picked up) still pending. */
s32 flag_event_pending_pickup(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
