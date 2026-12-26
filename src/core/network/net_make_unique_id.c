#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 online_session_state[];

// Build a token from a running counter and the field at +0x10.
s32 net_make_unique_id(s32 arg0) {
    s32 temp_a2 = online_session_state[1];
    s32 hi = (online_session_state[4] << 0x1C) | (arg0 << 0x18);
    online_session_state[1] = temp_a2 + 1;
    return hi | temp_a2;
}
