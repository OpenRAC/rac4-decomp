/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Stores two values at offsets 0xBC and 0xC0 of the network state. */
void net_set_ignore_list(s32 first, s32 second) {
    u8 *state = online_session_state;

    *(s32 *)(state + 0xBC) = first;
    *(s32 *)(state + 0xC0) = second;
}
