/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad[0x50];
} NetPeer;

typedef struct {
    u8 pad0[0x184];
    NetPeer *peers;
    u8 pad188[0x14];
    u16 peer_capacity;
    u16 connected_peer_count;
    u16 pending_reply_count;
    u16 host_index;
    u16 local_index;
} NetSession;

typedef struct {
    void *start;
    s32 size;
} NetSpan;

typedef struct {
    NetSpan spans[8];
    s32 total;
    s32 count;
} NetSpanList;

extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 dme_write_le32(u8 *p, u32 v);
extern s32 net_session_get_clock_ms(u32 *out);
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peer(void *state, void *peer, u16 key, void *spans);

/* Sends the host a clock request stamped with the local time. Does nothing while the local peer
   has no index; returns 0xD4E6 when the host index is out of range or is this peer. */
s32 net_session_request_clock(NetSession *session) {
    NetSpanList spans;
    u8 buf[6];
    u32 now;
    u8 *message = buf;
    u8 *p;

    if (session->host_index >= session->peer_capacity) {
        return 0xD4E6;
    }
    if (session->host_index == session->local_index) {
        return 0xD4E6;
    }
    if (session->local_index == 0xFFFE) {
        return 0;
    }
    p = message + 2;
    net_session_get_clock_ms(&now);
    dme_write_le32(p, now);
    dme_write_le16(message, net_make_message_header(0xF, 6));
    spans.count = 0;
    spans.total = 0;
    spans.spans[spans.count].start = message;
    spans.spans[spans.count].size = 6;
    spans.total += 6;
    spans.count++;
    return net_session_send_to_peer(session, &session->peers[session->host_index], 0xF000, &spans);
}
