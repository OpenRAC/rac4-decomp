/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

typedef struct { u16 header; u16 x; u16 idx; } LostPeerMessage;
/* Tells the host that peer x lost peer idx. Returns 2 for a null session, else the send result. */
s32 net_session_report_lost_peer(PalNetPeerState *session, u16 reporter, u16 lost_index) {
    PalNetSpans spans;
    LostPeerMessage message;
    if (session == 0) {
        return 2;
    }
    message.header = net_make_message_header(13, 6);
    message.x = reporter;
    spans.count = 0;
    message.idx = lost_index;
    spans.v[spans.count].data = &message;
    spans.total = 0;
    spans.v[spans.count].size = sizeof(message);
    spans.total += sizeof(message);
    spans.count++;
    return net_session_send_to_peer(session, &session->peers[session->f1A2], 0xF000, &spans);
}
