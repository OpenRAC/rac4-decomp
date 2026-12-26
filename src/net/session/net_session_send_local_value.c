/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/net_peers.h"
#include "names/net.h"

extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peer(PalNetPeerState *state, PalNetPeer *peer, u16 key, PalNetSpans *spans);

typedef struct { u16 header; u8 local_value; } LocalValueMessage;

// Sends a 4-byte type-2 header (with the state's byte at 0x1B8) to peer peer_index; 0xD4E6 when peer_index is out of range.
s32 net_session_send_local_value(PalNetPeerState *session, u16 peer_index) {
    LocalValueMessage message;
    PalNetSpans spans;
    if (peer_index >= session->peer_count) {
        return 0xD4E6;
    }
    message.header = net_make_message_header(2, 4);
    message.local_value = ((u8 *)session)[0x1B8];
    spans.count = 0;
    spans.v[spans.count].data = &message;
    spans.total = 0;
    spans.v[spans.count].size = sizeof(message);
    spans.total += sizeof(message);
    spans.count++;
    return net_session_send_to_peer(session, &session->peers[peer_index], 0xF000, &spans);
}
