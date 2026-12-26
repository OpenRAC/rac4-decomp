/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Callback that records the new host's client id and whether it is the local client. */
void net_on_host_changed(u8 *event) {
    u8 *state = online_session_state;

    s32 host_id = *(s32 *)(event + 4);

    state[0x250] = 0;
    *(s32 *)(state + 0x254) = host_id;
    if (*(s32 *)(state + 0x10) == *(s32 *)(event + 4)) {
        state[0x250] = 1;
    }
    state[0x251] = 1;
}
