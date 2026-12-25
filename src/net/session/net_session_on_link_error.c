/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    char _p14[0x14];
    A8 f28;
    s32 f30;
    char _p34[0x1C];
} Ent_50;

typedef struct {
    s32 f0;
    char _p4[0x180];
    Ent_50 *f184;
} Ctx;

extern s32 net_connection_get_address(s32, s32, A8 *, s32 *);
extern s32 net_session_find_peer_by_link(char *p, s32 target);
extern void func_01EBE4D8();
extern s32 net_session_on_peer_lost(s32, s32, s32, s32);

/* Records the peer address of handle h in its slot, then closes the duplicate handle or reports the slot. */
void net_session_on_link_error(Ctx *session, s32 link, s32 arg2)
{
    A8 address;
    s32 port;
    s32 peer_index;

    if (net_connection_get_address(session->f0, link, &address, &port) != 0) {
        return;
    }
    peer_index = net_session_find_peer_by_link((char *)session, link);
    if (peer_index == 0xFFFE) {
        func_01EBE4D8(session->f0, link);
        return;
    }
    if (link == session->f184[peer_index].f4) {
        session->f184[peer_index].f28 = address;
        session->f184[peer_index].f30 = port;
        if (session->f184[peer_index].f8 != 0) {
            func_01EBE4D8(session->f0, link);
            session->f184[peer_index].f4 = 0;
            session->f184[peer_index].fC = 0;
        } else {
            net_session_on_peer_lost((s32)session, link, 2, arg2);
        }
    } else if (link == session->f184[peer_index].f8) {
        session->f184[peer_index].f28 = address;
        session->f184[peer_index].f30 = port;
        if (session->f184[peer_index].f4 == 0) {
            net_session_on_peer_lost((s32)session, link, 2, arg2);
        } else {
            func_01EBE4D8(session->f0, link);
            session->f184[peer_index].f8 = 0;
            session->f184[peer_index].f10 = 0;
        }
    }
}
