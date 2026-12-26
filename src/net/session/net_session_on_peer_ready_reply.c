/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x20]; s32 ready_replied; char _p24[0x2C]; } Row;
typedef struct {
    char _p0[0x184];
    Row *peers;
    char _p188[0x14];
    u16 peer_capacity;
    char _p19E[2];
    u16 pending_reply_count;
    char _p1A2[0x22];
    s32 f1C4;
    char _p1C8[0x4C];
    void (*peers_ready_callback)(s32, s32, s32);
    s32 callback_context;
} NetSession;

extern void net_session_find_joined_peer(NetSession *, s32 *, u16 *);

/* In state 8 or 9, marks row peer_index done and counts it off; when none is left, notifies the callback and clears every row's mark. */
s32 net_session_on_peer_ready_reply(NetSession *session, u16 peer_index) {
    u16 local_index;
    s32 local_state;
    u32 i;

    local_state = 0;
    local_index = 0xFFFE;
    net_session_find_joined_peer(session, &local_state, &local_index);
    if ((u32)(local_state - 8) < 2) {
        session->peers[peer_index].ready_replied = 1;
        session->pending_reply_count--;
        if (session->pending_reply_count == 0) {
            session->peers_ready_callback(1, 1, session->callback_context);
            session->f1C4 = 1;
            for (i = 0; i < session->peer_capacity; i++) {
                session->peers[i].ready_replied = 0;
            }
        }
    }
    return 0;
}
