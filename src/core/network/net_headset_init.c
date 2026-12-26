#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 mp_headset_init(s32 (*alloc)(s32), void (*release)(s32));

s32 voice_headset_handle = 0;

// Clear the pending request and hand the channel over with no arguments.
s32 net_headset_init(void) {
    voice_headset_handle = -1;
    mp_headset_init(0, 0);
    return 0;
}
