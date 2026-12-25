/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    u8 padC[0x14];
    s32 f20;
    u8 pad24[0x10];
    u16 f34;
    u8 pad36[0x1A];
} Slot;

typedef struct {
    Slot **f0;
    u8 pad4[0xC];
    s32 f10;
    s32 f14;
} Query;

typedef struct {
    void *f0;
    u8 pad4[0x180];
    Slot *slots;
    Query *f188;
    u8 pad18C[0x10];
    u16 f19C;
    u16 f19E;
    u16 f1A0;
    u16 f1A2;
    u8 pad1A4[0x20];
    s32 f1C4;
    u8 pad1C8[0x10];
    u32 f1D8;
    u8 pad1DC[4];
    u16 f1E0;
    u16 f1E2;
    s32 f1E4;
    u8 pad1E8[8];
    void (*f1F0)(s32, s32, s32, void *);
    u8 pad1F4[4];
    void (*f1F8)(s32, void *);
    void (*f1FC)(s32, s32, void *);
    u8 pad200[8];
    void (*f208)(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    u8 pad20C[8];
    void (*f214)(s32, s32, void *);
    void *f218;
} Conn;

extern void func_01EB7DB8(Conn *);
/* Packs a message's type and length into its header; it reads nothing but its arguments. */
extern s32 net_make_message_header(s32, s32) __attribute__((pure));
extern u16 net_session_find_peer_by_link(Conn *, void *);
extern void func_01EB9880(Conn *, s32 *, u16 *);
extern s32 net_session_send_to_peers(Conn *, void *, u32, u16, IovList *);
extern s32 net_session_pick_new_host(Conn *, u16 *);
extern s32 net_session_notify_peer_lost(s32, Conn *, s32, u16, u16);
extern s32 net_session_broadcast_removal_if_next(Conn *, u16, u16);
extern s32 func_01EBC2E8(Conn *, Query *, u16);
extern s32 func_01EBCEE0(Conn *);
extern void net_session_clear_peer(Conn *, Slot *);
extern void func_01EBE4D8(void *, void *);

/* Ends the session: the link itself is lost. */
static __inline__ s32 lost(Conn *c) {
    func_01EB7DB8(c);
    if (c->f1F0 != NULL) {
        c->f1F0(0xFFFE, 0, 0xD4E5, c->f218);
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

    func_01EB9880(session, &local_state, &local_index);
    peer_index = net_session_find_peer_by_link(session, link);
    if (peer_index == 0xFFFE) {
        func_01EBE4D8(session->f0, link);
        if (local_state == 7 || local_state == 0) {
            return lost(session);
        }
        return 0;
    }
    lost_peer = &session->slots[peer_index];
    if (session->f188 != NULL) {
        for (i = 0; i < session->f1D8; i++) {
            Query *group = &session->f188[i];

            if (lost_peer == group->f0[peer_index]) {
                group->f0[peer_index] = NULL;
                group->f10--;
                result = func_01EBC2E8(session, group, local_index);
                if (result != 0) {
                    return result;
                }
            }
        }
    }
    if (lost_peer->f4 != NULL) {
        func_01EBE4D8(session->f0, lost_peer->f4);
        lost_peer->f4 = NULL;
    }
    if (lost_peer->f8 != NULL) {
        func_01EBE4D8(session->f0, lost_peer->f8);
        lost_peer->f8 = NULL;
    }
    if (local_state == 7 && local_index != 0xFFFE) {
        if (peer_index != session->f1A2) {
            lost_peer->f0 = 5;
            return 0;
        }
        return lost(session);
    }
    if (local_state == 0 || local_state == 7) {
        return lost(session);
    }
    session->f1FC(peer_index, 1, session->f218);
    if ((u32)(lost_peer->f0 - 3) < 2U) {
        session->f19E--;
        if (session->f1E2 >= lost_peer->f34 && session->f1C4 == 0 && lost_peer->f20 == 0) {
            if (--session->f1A0 == 0) {
                session->f214(1, 1, session->f218);
                session->f1C4 = 1;
                for (i = 0; i < session->f19C; i++) {
                    session->slots[i].f20 = 0;
                }
            }
        }
    }
    if (lost_peer->f0 == 4) {
        net_session_pick_new_host(session, &new_host);
    }
    if (session->f1E4 != 0) {
        net_session_notify_peer_lost(cause, session, local_state, local_index, peer_index);
    } else {
        net_session_broadcast_removal_if_next(session, local_index, peer_index);
    }
    net_session_clear_peer(session, lost_peer);
    if (new_host != 0xFFFE) {
        session->f1F8(new_host, session->f218);
        if (session->f1C4 != 0) {
            IovList l;
            u16 msg;

            session->f1C4 = 0;
            session->f1E2 = session->f1E0;
            session->f1A0 += session->f19E;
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
            if (session->f1A0 == 0) {
                session->f214(1, 1, session->f218);
                session->f1C4 = 1;
                for (i = 0; i < session->f19C; i++) {
                    session->slots[i].f20 = 0;
                }
            }
        }
        if (new_host == local_index) {
            func_01EBCEE0(session);
        }
    }
    if (session->f208 != NULL) {
        session->f208(session->f218, peer_index, 0, 0, 0, 0, 0, 0, 0xF);
    }
    return 0;
}
