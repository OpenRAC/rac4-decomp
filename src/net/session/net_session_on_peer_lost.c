/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

typedef struct {
    s32 state;
    void *first_link;
    void *second_link;
    u8 padC[0x14];
    s32 ready_replied;
    u8 pad24[0x10];
    u16 join_number;
    u8 pad36[0x1A];
} Slot;

typedef struct {
    Slot **member_peers;
    u8 pad4[0xC];
    s32 member_count;
    s32 relay_mode;
} Query;

typedef struct {
    void *endpoint;
    u8 pad4[0x180];
    Slot *peers;
    Query *groups;
    u8 pad18C[0x10];
    u16 peer_capacity;
    u16 connected_peer_count;
    u16 pending_reply_count;
    u16 host_index;
    u8 pad1A4[0x20];
    s32 f1C4;
    u8 pad1C8[0x10];
    u32 group_capacity;
    u8 pad1DC[4];
    u16 last_join_number;
    u16 migration_join_number;
    s32 f1E4;
    u8 pad1E8[8];
    void (*connect_callback)(s32, s32, s32, void *);
    u8 pad1F4[4];
    void (*new_host_callback)(s32, void *);
    void (*peer_event_callback)(s32, s32, void *);
    u8 pad200[8];
    void (*f208)(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    u8 pad20C[8];
    void (*peers_ready_callback)(s32, s32, void *);
    void *callback_context;
} Conn;

extern void net_peer_group_close_transports(Conn *);
/* Packs a message's type and length into its header; it reads nothing but its arguments. */
extern s32 net_make_message_header(s32, s32) __attribute__((pure));
extern u16 net_session_find_peer_by_link(Conn *, void *);
extern void net_session_find_joined_peer(Conn *, s32 *, u16 *);
extern s32 net_session_send_to_peers(Conn *, void *, u32, u16, IovList *);
extern s32 net_session_pick_new_host(Conn *, u16 *);
extern s32 net_session_notify_peer_lost(s32, Conn *, s32, u16, u16);
extern s32 net_session_broadcast_removal_if_next(Conn *, u16, u16);
extern s32 net_relay_get_forward_links(Conn *, Query *, u16);
extern s32 func_01EBCEE0(Conn *);
extern void net_session_clear_peer(Conn *, Slot *);
extern void net_conn_disconnect(void *, void *);

/* Ends the session: the link itself is lost. */
static __inline__ s32 lost(Conn *c) {
    net_peer_group_close_transports(c);
    if (c->connect_callback != NULL) {
        c->connect_callback(0xFFFE, 0, 0xD4E5, c->callback_context);
    }
    return 0xD4E5;
}

/* Handles the loss of a peer: drops its queries and links, tells the owner, lets another peer take over, and ends the session when the link itself is lost. */
s32 net_session_on_peer_lost(Conn *session, void *link, s32 cause) {
    u16 peer_index = 0xFFFE;
    u16 local_index = 0xFFFE;
    u16 new_host = 0xFFFE;
    s32 local_state = 0;
    Slot *lost_peer;
    s32 result;
    u32 i;

    net_session_find_joined_peer(session, &local_state, &local_index);
    peer_index = net_session_find_peer_by_link(session, link);
    if (peer_index == 0xFFFE) {
        net_conn_disconnect(session->endpoint, link);
        if (local_state == 7 || local_state == 0) {
            return lost(session);
        }
        return 0;
    }
    lost_peer = &session->peers[peer_index];
    if (session->groups != NULL) {
        for (i = 0; i < session->group_capacity; i++) {
            Query *group = &session->groups[i];

            if (lost_peer == group->member_peers[peer_index]) {
                group->member_peers[peer_index] = NULL;
                group->member_count--;
                result = net_relay_get_forward_links(session, group, local_index);
                if (result != 0) {
                    return result;
                }
            }
        }
    }
    if (lost_peer->first_link != NULL) {
        net_conn_disconnect(session->endpoint, lost_peer->first_link);
        lost_peer->first_link = NULL;
    }
    if (lost_peer->second_link != NULL) {
        net_conn_disconnect(session->endpoint, lost_peer->second_link);
        lost_peer->second_link = NULL;
    }
    if (local_state == 7 && local_index != 0xFFFE) {
        if (peer_index != session->host_index) {
            lost_peer->state = 5;
            return 0;
        }
        return lost(session);
    }
    if (local_state == 0 || local_state == 7) {
        return lost(session);
    }
    session->peer_event_callback(peer_index, 1, session->callback_context);
    if ((u32)(lost_peer->state - 3) < 2U) {
        session->connected_peer_count--;
        if (session->migration_join_number >= lost_peer->join_number && session->f1C4 == 0 && lost_peer->ready_replied == 0) {
            if (--session->pending_reply_count == 0) {
                session->peers_ready_callback(1, 1, session->callback_context);
                session->f1C4 = 1;
                for (i = 0; i < session->peer_capacity; i++) {
                    session->peers[i].ready_replied = 0;
                }
            }
        }
    }
    if (lost_peer->state == 4) {
        net_session_pick_new_host(session, &new_host);
    }
    if (session->f1E4 != 0) {
        net_session_notify_peer_lost(cause, session, local_state, local_index, peer_index);
    } else {
        net_session_broadcast_removal_if_next(session, local_index, peer_index);
    }
    net_session_clear_peer(session, lost_peer);
    if (new_host != 0xFFFE) {
        session->new_host_callback(new_host, session->callback_context);
        if (session->f1C4 != 0) {
            IovList l;
            u16 msg;

            session->f1C4 = 0;
            session->migration_join_number = session->last_join_number;
            session->pending_reply_count += session->connected_peer_count;
            msg = net_make_message_header(0x10, 2);
            l.count = 0;
            l.total = 0;
            l.v[l.count].p = &msg;
            l.v[l.count].n = sizeof(msg);
            l.total += sizeof(msg);
            l.count++;
            result = net_session_send_to_peers(session, NULL, 0, 0xF000, &l);
            if (result != 0 && result != 0xD2F3) {
                return result;
            }
            if (session->pending_reply_count == 0) {
                session->peers_ready_callback(1, 1, session->callback_context);
                session->f1C4 = 1;
                for (i = 0; i < session->peer_capacity; i++) {
                    session->peers[i].ready_replied = 0;
                }
            }
        }
        if (new_host == local_index) {
            func_01EBCEE0(session);
        }
    }
    if (session->f208 != NULL) {
        session->f208(session->callback_context, peer_index, 0, 0, 0, 0, 0, 0, 0xF);
    }
    return 0;
}
