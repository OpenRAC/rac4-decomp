/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Appends a value to the 16-entry ring at +0x15AC of the network state. */
void net_kicked_ids_push(s32 id) {
    u8 *state = online_session_state;
    s32 index = *(s32 *)(state + 0x15EC);
    s32 *ring = (s32 *)(state + 0x15AC);

    ring[index] = id;
    index++;
    *(s32 *)(state + 0x15EC) = index;
    if (index >= 16) {
        *(s32 *)(state + 0x15EC) = 0;
    }
}
