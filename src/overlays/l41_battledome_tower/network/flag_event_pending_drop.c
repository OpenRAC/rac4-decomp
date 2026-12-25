#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the flag has a type 2 event (dropped) still pending. */
s32 flag_event_pending_drop(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
