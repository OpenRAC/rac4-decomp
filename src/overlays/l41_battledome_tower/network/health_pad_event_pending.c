#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the health pad has a pending network event of type 0. */
s32 health_pad_event_pending(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
