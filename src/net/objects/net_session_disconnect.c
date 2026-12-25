/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_ring_peek(s32, s32, s32);
extern s32 func_01EA71C8(void *object, s32 *out);
extern void rt_socket_close(void *arg0);
extern s32 *net_session_get(u32 i);
extern s32 net_link_send_all(s32, s32, s32, s32);
extern s32 func_01EC72E0(s32);
extern s32 func_01EC7920(s32, void *, s32, s32);
extern s32 D_0016954C;

/* Disconnects a session: flushes pending data, sends a disconnect message with the reason,
   closes both sockets and leaves the session in state 1. */
void net_session_disconnect(u32 index, s32 reason)
{
    s8 reason_byte;
    s32 pending;
    s32 *session;
    s32 state;
    s32 send_queue;
    s32 link;
    s32 *link_slot;
    u32 i;

    session = net_session_get(index);
    if (session == NULL) {
        return;
    }
    state = session[2];
    if (state == 1) {
        return;
    }
    link = session[0x27];
    if (link != 0) {
        if (state == 8) {
            pending = 0;
            send_queue = link + 0x6C;
            func_01EA71C8((void *)send_queue, &pending);
            if (pending != 0) {
                func_01EC72E0(pending);
                if (dme_ring_peek(D_0016954C, send_queue, pending) == 0) {
                    net_link_send_all(link, D_0016954C, pending, 0x2710);
                    if (func_01EA71C8((void *)send_queue, &pending) == 0 && pending != 0) {
                        func_01EC72E0(pending);
                        if (dme_ring_peek(D_0016954C, send_queue, pending) == 0) {
                            net_link_send_all(link, D_0016954C, pending, 0x2710);
                        }
                    }
                }
            }
        }
        reason_byte = reason;
        session[2] = 9;
        func_01EC7920(link, &reason_byte, 1, 0x20);
    }
    i = 0;
    session[2] = 0xA;
    link_slot = &session[0x25];
    do {
        link = *link_slot;
        link_slot++;
        if (link != 0) {
            rt_socket_close((void *)((s32 *)link)[7]);
        }
        i += 1;
    } while (i < 2U);
    session[2] = 1;
}
