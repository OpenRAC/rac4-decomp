/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 message_header; u16 idx; u16 seq; } Hdr6;
typedef struct { char _p0[0x34]; u16 join_number; char _p36[0x1A]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *peers; } Conn_188;
extern u16 net_make_message_header(s32, s32);
extern s32 net_session_send_to_peers(Conn_188 *, s32, s32, u16, IovList *);
/* Tells all connected peers that peer idx, with its join number, is removed. */
s32 net_session_broadcast_peer_removed(Conn_188 *session, u16 peer_index) {
    IovList spans;
    Hdr6 message;
    message.message_header = net_make_message_header(3, 6);
    spans.count = 0;
    message.idx = peer_index;
    spans.total = 0;
    message.seq = session->peers[peer_index].join_number;
    spans.v[spans.count].p = &message;
    spans.v[spans.count].n = sizeof(message);
    spans.total += sizeof(message);
    spans.count++;
    net_session_send_to_peers(session, 0, 0, 0xF000, &spans);
    return 0;
}
