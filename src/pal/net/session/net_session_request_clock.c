/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/pal/net.h"

extern s32 dme_write_le16(u8 *out, s32 value);
extern s32 dme_write_le32(u8 *out, u32 value);
extern s32 net_session_get_clock_ms(u32 *out);

/* Sends the host a clock request stamped with the local time. Does nothing while the local peer
   has no index; returns 0xD4E6 when the host index is out of range or is this peer. */
s32 net_session_request_clock(PalNetPeerState *state)
{
    PalNetSpans spans;
    u8 packet[6];
    u8 *header = packet;
    u8 *payload;
    u32 timestamp;
    u16 active = state->f1A2;
    u16 assigned;

    if (active >= state->peer_count) return 0xD4E6;
    assigned = state->f1A4;
    if (active == assigned) return 0xD4E6;
    if (assigned == 0xFFFE) return 0;
    payload = packet + 2;
    net_session_get_clock_ms(&timestamp);
    dme_write_le32(payload, timestamp);
    dme_write_le16(header, net_make_message_header(15, sizeof(packet)));
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].data = header;
    spans.v[spans.count].size = sizeof(packet);
    spans.total += sizeof(packet);
    spans.count++;
    return net_session_send_to_peer(state, &state->peers[state->f1A2], 0xF000, &spans);
}
