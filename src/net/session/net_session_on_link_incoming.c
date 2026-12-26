/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/net.h"

extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern s32 net_session_claim_free_peer(char *p);
extern void net_session_note_incoming_key(void *, void *);
extern s32 func_01EBCF88(void *o, void *a1);
extern void net_session_clear_peer(void *arg0, void *arg1);
extern s32 net_connection_set_queue_size(s32 o, void *c, s32 which, u32 a3);
extern s32 func_01EBDEF0(void *arg0, u16 *arg1);
extern void net_connection_set_user_data(s32 *a0, s32 a1);
extern void net_connection_accept(s32, void *);

typedef struct {
    s32 endpoint;
    char pad4[0x180];
    char *peers;
    char pad188[0x40];
    s32 accepts_joins;
    char pad1CC[4];
    u32 first_queue_size;
    u32 second_queue_size;
} NetSession;

typedef struct {
    s32 state;
    void *first_link;
    char pad8[0x1C];
    u16 f24[8];
    s16 join_number;
    char pad36[0x1A];
} NetPeer;

/* Handles an incoming link. A host that accepts joins gives it a free peer slot and accepts it,
   or rejects it when full; otherwise the link is held in the pending table. */
/* Handles a message by registering the sender in the object's table of 0x50-byte entries. */
void net_session_on_link_incoming(NetSession *session, void *link)
{
    s32 local_state = 0;
    s32 peer_index = 0xFFFE;
    u16 local_index = peer_index;
    NetPeer *peer;

    net_session_find_joined_peer(session, &local_state, &local_index);
    if (local_state == 9) {
        if (session->accepts_joins == 0) {
            net_session_note_incoming_key(session, link);
            return;
        }
        peer_index = net_session_claim_free_peer((char *)session);
        if (peer_index != 0xFFFE) {
            peer = (NetPeer *)(session->peers + peer_index * 0x50);
            net_session_clear_peer(session, peer);
            peer->first_link = link;
            peer->state = 2;
            func_01EBDEF0(link, peer->f24);
            peer->join_number = 0;
            func_01EBCF88(session, link);
            net_connection_set_user_data((s32 *)link, peer_index);
            net_connection_accept(session->endpoint, link);
            net_connection_set_queue_size(session->endpoint, link, 0, session->first_queue_size);
            net_connection_set_queue_size(session->endpoint, link, 1, session->second_queue_size);
            return;
        }
        net_conn_reject((s32 *)session->endpoint, link);
        return;
    }
    net_session_note_incoming_key(session, link);
}
