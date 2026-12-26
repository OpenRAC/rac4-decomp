/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 message_header; u16 idx; u8 f4; } Hdr6;
typedef struct { s32 state; u8 pad4[0x1C - 4]; s32 join_report_pending; u8 pad20[0x34 - 0x20]; u16 join_number; u8 pad36[0x50 - 0x36]; } Slot;
typedef struct {
    u8 pad0[0x184];
    Slot *peers;
    s32 groups;
    u8 pending_group_index;
    u8 pad18D[0x19C - 0x18D];
    u16 peer_capacity;
    u16 connected_peer_count;
    u16 pending_reply_count;
    u16 host_index;
    u16 local_index;
    u8 pad1A6[0x1F0 - 0x1A6];
    void (*connect_callback)(u16, s32, s32, s32);
    u8 pad1F4[0x1FC - 0x1F4];
    void (*peer_event_callback)(u16, s32, s32);
    u8 pad200[0x218 - 0x200];
    s32 callback_context;
} Conn;

extern s32 net_group_join(Conn *, u8);
extern u16 net_make_message_header(s32, s32);
extern s32 net_session_send_to_peer(void *, void *, u16, IovList *);

/* Once no peer is still connecting or lost, moves the local peer from joining (state 7) to
   connected (8), reports its place through the callback and greets the peers that joined before
   it. Returns 0, 3 without that callback, or a send error. */
s32 net_session_try_finish_join(Conn *session) {
    Hdr6 report;
    IovList spans;
    u16 message;
    s32 local_state;
    s32 connected_count = 0;
    s32 join_place = 1;
    s32 connecting_count = 0;
    s32 lost_count = 0;
    s32 result;
    u16 local_index = 0xFFFE;
    u16 join_number;
    u16 i;
    Slot *peer;
    Slot *peers;

    if (session->local_index == local_index) {
        return 0;
    }
    local_index = session->local_index;
    peers = session->peers;
    local_state = peers[local_index].state;
    join_number = peers[local_index].join_number;
    for (i = 0; i < session->peer_capacity; i++) {
        switch (peers[i].state) {
        case 0:
            break;
        case 1:
        case 2:
            connecting_count++;
            break;
        case 3:
        case 4:
            connected_count++;
            if (peers[i].join_number < join_number) {
                join_place++;
            }
            break;
        case 5:
            report.message_header = net_make_message_header(0x12, 6);
            spans.count = 0;
            spans.total = 0;
            report.idx = i;
            report.f4 = 0;
            spans.v[spans.count].p = &report;
            spans.v[spans.count].n = sizeof(report);
            spans.total += sizeof(report);
            spans.count++;
            result = net_session_send_to_peer(session, &peers[session->host_index], 0xF000, &spans);
            if (result != 0) {
                return result;
            }
            peers = session->peers;
            peers[i].state = 6;
            lost_count++;
            break;
        case 6:
            lost_count++;
            break;
        case 7:
        case 8:
        case 9:
            break;
        }
    }
    if (local_state != 7 || connecting_count != 0 || connected_count == 0) {
        return 0;
    }
    if (lost_count != 0) {
        return 0;
    }
    peers[local_index].state = 8;
    if (session->connect_callback == NULL) {
        return 3;
    }
    session->connect_callback(local_index, join_place, 0, session->callback_context);
    peer = session->peers;
    for (i = 0; i < session->peer_capacity; i++) {
        if (peer->state == 3 || peer->state == 4) {
            if (peer->join_report_pending != 0) {
                peer->join_report_pending = 0;
                session->peer_event_callback(i, 0, session->callback_context);
            } else if (peer->join_number < join_number) {
                message = net_make_message_header(1, 2);
                spans.count = 0;
                spans.total = 0;
                spans.v[spans.count].p = &message;
                spans.v[spans.count].n = sizeof(message);
                spans.total += sizeof(message);
                spans.count++;
                result = net_session_send_to_peer(session, peer, 0xF000, &spans);
                if (result != 0) {
                    return result;
                }
                session->connected_peer_count++;
            }
        }
        peer++;
    }
    if (session->groups != 0 && session->pending_group_index != 0xFF) {
        net_group_join(session, session->pending_group_index);
        session->pending_group_index = 0xFF;
    }
    return 0;
}
