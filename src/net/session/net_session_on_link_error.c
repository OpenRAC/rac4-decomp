/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[8]; } NetAddressBytes;

typedef struct {
    s32 state;
    s32 first_link;
    s32 second_link;
    s32 first_link_up;
    s32 second_link_up;
    char _p14[0x14];
    NetAddressBytes address;
    s32 port;
    char _p34[0x1C];
} Ent_50;

typedef struct {
    s32 endpoint;
    char _p4[0x180];
    Ent_50 *peers;
} Ctx;

extern s32 net_connection_get_address(s32, s32, NetAddressBytes *, s32 *);
extern s32 net_session_find_peer_by_link(char *p, s32 target);
extern void net_conn_disconnect();
extern s32 net_session_on_peer_lost(s32, s32, s32, s32);

/* Records the peer address of handle h in its slot, then closes the duplicate handle or reports the slot. */
void net_session_on_link_error(Ctx *session, s32 link, s32 arg2)
{
    NetAddressBytes address;
    s32 port;
    s32 peer_index;

    if (net_connection_get_address(session->endpoint, link, &address, &port) != 0) {
        return;
    }
    peer_index = net_session_find_peer_by_link((char *)session, link);
    if (peer_index == 0xFFFE) {
        net_conn_disconnect(session->endpoint, link);
        return;
    }
    if (link == session->peers[peer_index].first_link) {
        session->peers[peer_index].address = address;
        session->peers[peer_index].port = port;
        if (session->peers[peer_index].second_link != 0) {
            net_conn_disconnect(session->endpoint, link);
            session->peers[peer_index].first_link = 0;
            session->peers[peer_index].first_link_up = 0;
        } else {
            net_session_on_peer_lost((s32)session, link, 2, arg2);
        }
    } else if (link == session->peers[peer_index].second_link) {
        session->peers[peer_index].address = address;
        session->peers[peer_index].port = port;
        if (session->peers[peer_index].first_link == 0) {
            net_session_on_peer_lost((s32)session, link, 2, arg2);
        } else {
            net_conn_disconnect(session->endpoint, link);
            session->peers[peer_index].second_link = 0;
            session->peers[peer_index].second_link_up = 0;
        }
    }
}
