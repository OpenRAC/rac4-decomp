/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

typedef struct {
    s32 state;
    u8 _p4[0x34 - 0x4];
    u16 join_number;
    u8 _p36[0x50 - 0x36];
} Slot;

typedef struct {
    s32 endpoint;
    u8 _p4[0x184 - 0x4];
    Slot *peers;
    u8 _p188[0x19C - 0x188];
    u16 peer_capacity;
    u16 _p19E;
    u16 _p1A0;
    u16 host_index;
    u16 local_index;
    u8 _p1A6[0x1E0 - 0x1A6];
    u16 last_join_number;
    u8 _p1E2[0x210 - 0x1E2];
    void (*peer_linked_callback)(s32, u16);
    u8 _p214[0x218 - 0x214];
    s32 callback_context;
} Conn;

extern s32 *net_callbacks_pal;

extern s32 net_make_message_header(s32, s32);
extern s32 dme_write_le16(u8 *, s32);
extern s32 dme_write_le32(u8 *, u32);
extern s32 net_server_clock_advance(u32 *);
extern s32 net_session_send_to_peer(void *, void *, u16, IovList *);
extern s32 net_session_send_local_value(void *, s32);
extern s32 net_session_queue_peer_info(void *, u16, u16);

/* Moves the slot of peer peer_index on (2 -> 3, 1 -> 4). When this side is the host, links the
   new peer with every connected one, then reports the join and sends the clock. */
void net_session_on_peer_link_ready(Conn *session, Slot *peer, u16 peer_index)
{
    IovList spans;
    u8 join_message[0x42];
    u8 clock_message[0xA];
    u32 now;
    u8 *p;
    u16 local_index = session->local_index;
    u16 host_index = session->host_index;
    Slot *other;
    u16 i;
    s32 *tbl;

    if (peer->state == 2) {
        peer->state = 3;
        if (host_index == local_index) {
            if (peer->join_number == 0) {
                peer->join_number = ++session->last_join_number;
            }
            if (net_session_queue_peer_info(session, host_index, peer_index) != 0) {
                return;
            }
            other = session->peers;
            for (i = 0; i < session->peer_capacity; i++) {
                if (other->state == 3 && i != peer_index && i != local_index) {
                    if (net_session_queue_peer_info(session, i, peer_index) != 0) {
                        return;
                    }
                    if (net_session_queue_peer_info(session, peer_index, i) != 0) {
                        return;
                    }
                }
                other++;
            }
            if (net_session_queue_peer_info(session, peer_index, peer_index) != 0) {
                return;
            }
            tbl = net_callbacks_pal;
            if (tbl != NULL) {
                *(u16 *)join_message = net_make_message_header(0x11, 0x42);
                ((void (*)(s32, s32, u8 *))tbl[0x28 / 4])(-1, 0, join_message + 2);
                spans.count = 0;
                spans.total = 0;
                spans.v[spans.count].p = join_message;
                spans.v[spans.count].n = 0x42;
                spans.total += 0x42;
                spans.count++;
                if (net_session_send_to_peer(session, peer, 0xF000, &spans) != 0) {
                    return;
                }
            }
        }
    } else if (peer->state == 1) {
        peer->state = 4;
    } else {
        return;
    }
    if (net_session_send_local_value(session, peer_index) != 0) {
        return;
    }
    if (session->peer_linked_callback != NULL) {
        session->peer_linked_callback(session->callback_context, peer_index);
    }
    if (local_index != host_index) {
        return;
    }
    /* Clock message: u16 header, then two u32 fields at offsets 2 and 6. */
    p = clock_message;
    dme_write_le32(p + 2, 0);
    p += 6;
    net_server_clock_advance(&now);
    dme_write_le32(p, now);
    dme_write_le16(clock_message, net_make_message_header(0xF, 0xA));
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].p = clock_message;
    spans.v[spans.count].n = 0xA;
    spans.total += 0xA;
    spans.count++;
    net_session_send_to_peer(session, &session->peers[peer_index], 0xF000, &spans);
}
