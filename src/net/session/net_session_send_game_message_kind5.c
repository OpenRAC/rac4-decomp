/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_peers.h"
#include "names/net.h"

extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_control_message_pack(u8 *arg0, u32 arg1, u32 *arg2, u8 arg3, u16 arg4, u32 arg5);

/* Builds a kind-5 request and queues it on the slot peer_index of the connection. */
s32 net_session_send_game_message_kind5(PalNetPeerState *session, s32 arg1, u32 arg2, s32 arg3, u16 peer_index)
{
    PalNetSpans spans;
    u8 buf[16];
    u32 length;
    u8 *packet;
    s32 result;
    u32 n;

    packet = buf;
    length = 0;
    if (session == 0) {
        return 2;
    }
    if (peer_index >= session->peer_count) {
        return 0xD4E6;
    }
    if (peer_index == session->f1A4) {
        return 0xD4E6;
    }
    result = net_control_message_pack(packet + 2, 5, &length, arg3, arg1, arg2);
    if (result != 0) {
        return result;
    }
    dme_write_le16(packet, net_make_message_header(0xE, (u16)(length + 2)));
    n = length;
    spans.count = 0;
    spans.v[spans.count].data = packet;
    spans.total = 0;
    spans.v[spans.count].size = n + 2;
    spans.total += n + 2;
    spans.count++;
    return net_session_send_to_peer(session, &session->peers[peer_index], 0xF000, &spans);
}
