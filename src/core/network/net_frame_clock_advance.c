#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 online_session_state[];

s32 net_frame_clock_advance_count = 0;

// Increments a global counter and bumps the s32 at 0x172160+0x218 by 0x10 plus a carry from count % 3.
void net_frame_clock_advance(void) {
    s32 count = net_frame_clock_advance_count + 1;
    net_frame_clock_advance_count = count;
    online_session_state[0x86] = online_session_state[0x86] + 0x10 + (count % 3 != 0);
}
