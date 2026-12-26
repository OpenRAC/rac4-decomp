#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

u8 net_time_request_pending = 0;
extern u8 online_session_state[];

/* Reply callback of the periodic time request: clears the pending flag and records the current
   network time. */
void net_on_time_reply(void) {
    u8 *state = online_session_state;

    net_time_request_pending = 0;
    *(s32 *)(state + 0x7F4) = *(s32 *)(state + 0x218);
}
