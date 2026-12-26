#include "common.h"
#include "names/net.h"

/* Handles a keepalive message: marks the peer (its flag at +0x18) as heard from. Returns 0. */
s32 net_session_on_keepalive(u8 *session, s32 peer_index) {
    s32 i;
    s32 off;
    u8 *peer;

    i = peer_index & 0xFFFF;
    off = ((i << 2) + i) << 4;
    peer = (u8 *)(off + *(s32 *)(session + 0x184));
    if (*(s32 *)(peer + 0x18) != 1) {
        *(s32 *)(peer + 0x18) = 1;
    }
    return 0;
}
