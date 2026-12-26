/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/levels.h"

extern s32 moby_guber_event_find(s32, s32, s32);

/* Returns 1 when the moby has a network event of type 3 and the given pointer is that event's
   data (12 bytes past the event). */
s32 team_upgrade_event3_matches(s32 moby, s32 data) {
    s32 event = moby_guber_event_find(moby, 3, 0);
    return event != 0 && (event + 0xC) == data;
}
