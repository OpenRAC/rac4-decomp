/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

typedef struct { u16 f0; u16 idx; u8 f4; s8 f5; } PeerQueryMessage;
extern void net_peer_group_close_transports(u8 *arg0);
extern void net_session_clear_peer(void *, void *);

/* Handles a message about a lost peer. The host answers peer sender with whether that slot is
   empty; another peer then clears the slot, or ends the session with 0xD4E5 when it is not. */
s32 net_session_on_peer_query(u8 *session, u16 sender, u8 *message) {
    PalNetPeerState *state = (PalNetPeerState *)session;
    PeerQueryMessage query;
    PalNetSpans spans;
    u16 local_index;
    s32 result;

    __builtin_memcpy(&query, message, 6);
    local_index = *(u16 *)(session + 0x1A4);
    if (local_index == 0xFFFE) {
        goto zero;
    }
    if (local_index == state->f1A2) {
        if (query.idx >= state->peer_count) {
            return 0xD4E6;
        }
        if (*(s32 *)(*(u8 **)(session + 0x184) + query.idx * 0x50) == 0) {
            query.f4 = 1;
        } else {
            query.f4 = 0;
        }
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].data = &query;
        spans.v[spans.count].size = 6;
        spans.total += 6;
        spans.count++;
        result = net_session_send_to_peer(state, (PalNetPeer *)(*(u8 **)(session + 0x184) + sender * 0x50), 0xF000, &spans);
        if (result != 0) {
            return result;
        }
        goto zero;
    }
    if (local_index == 0xFFFE) {
        goto zero;
    }
    if (query.f4 != 0) {
        net_session_clear_peer(session, *(u8 **)(session + 0x184) + query.idx * 0x50);
        return 0;
    }
    net_peer_group_close_transports(session);
    if (*(s32 *)(session + 0x1F0) != 0) {
        ((void (*)(s32, s32, s32, s32))*(s32 *)(session + 0x1F0))(0xFFFE, 0, 0xD4E5, *(s32 *)(session + 0x218));
    }
    return 0xD4E5;
zero:
    return 0;
}
