#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_headset_open(void);
s32 headset_sync_request(s32, void *);
void headset_take_enum_hint(void *);
s32 voice_headset_state = 0;

/* Probes with a status word; when it is not 1 and `voice_headset_state` is 1, calls `voice_headset_open`, then passes the global's address to `headset_take_enum_hint`. */
s32 voice_headset_poll_connection(void) {
    s32 sp0;

    sp0 = 0;
    if (headset_sync_request(1, &sp0) == 1) {
        return 0;
    }
    if (voice_headset_state == 1) {
        sp0 = voice_headset_open();
    }
    headset_take_enum_hint(&voice_headset_state);
    return sp0;
}
