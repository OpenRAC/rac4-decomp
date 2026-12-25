#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the flag has a type 3 event (new home position) still pending. */
s32 flag_event_pending_home(s32 moby) {
    return moby_guber_event_find(moby, 3, 0) != 0;
}
