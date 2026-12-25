#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the flag has a type 1 event (returned or brought in) still pending. */
s32 flag_event_pending_return(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
