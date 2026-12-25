#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns 1 when the item stand has a type 0 event still pending. */
s32 item_stand_event_pending_item(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
