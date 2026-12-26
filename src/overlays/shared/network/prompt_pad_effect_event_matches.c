/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

extern s32 moby_guber_event_find(s32, s32, s32);

/* Returns 1 when the moby has a network event of type 0xA and the given pointer is that event's
   data (12 bytes past the event). */
s32 prompt_pad_effect_event_matches(s32 moby, s32 data) {
    s32 event = moby_guber_event_find(moby, 0xA, 0);
    return event != 0 && (event + 0xC) == data;
}
