/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x1C]; s32 join_report_pending; char _p20[0x30]; } Slot_50;
typedef struct {
    char _p0[0x184];
    Slot_50 *peers;
    char _p188[0x16];
    u16 connected_peer_count;
    char _p1A0[0x5C];
    void (*peer_event_callback)(u16, s32, s32);
    char _p200[0x18];
    s32 callback_context;
} Conn_21c;
extern void net_session_find_joined_peer(Conn_21c *, s32 *, u16 *);
/* Counts a greeting from peer peer_index. Once the local peer is connected it reports the peer through
   the connect callback; before that it marks the peer to be reported later. */
s32 net_session_on_greeting(Conn_21c *session, u16 peer_index) {
    u16 local_index = 0xFFFE;
    s32 local_state = 0;
    net_session_find_joined_peer(session, &local_state, &local_index);
    session->connected_peer_count++;
    if (local_state == 8 || local_state == 9) {
        session->peer_event_callback(peer_index, 0, session->callback_context);
    } else {
        session->peers[peer_index].join_report_pending = 1;
    }
    return 0;
}
