/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_peers.h"
#include "names/net.h"

extern s32 net_data_message_pack(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, void *arg7, u32 arg_sp0);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);

/* Packs a game message with `net_data_message_pack` behind a type-14 header and sends it to peer peer_index.
   Returns 0xD4E6 for an index out of range or the local peer. */
s32 net_session_send_game_message(PalNetPeerState *session, s32 arg1, u8 arg2, void *arg3, s32 arg4, void *arg5, u32 arg6, u16 peer_index) {
    PalNetSpans spans;
    u8 buf[0x200];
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
    result = net_data_message_pack(packet + 2, 0x1FE, (s32 *)&length, arg4 & 0xFF, arg1, arg2, arg3, arg5, arg6);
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
