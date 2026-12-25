/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x1C]; s32 f1C; char _p20[0x30]; } Slot_50;
typedef struct {
    char _p0[0x184];
    Slot_50 *slots;
    char _p188[0x16];
    u16 f19E;
    char _p1A0[0x5C];
    void (*f1FC)(u16, s32, s32);
    char _p200[0x18];
    s32 f218;
} Conn_21c;
extern void func_01EB9880(Conn_21c *, s32 *, u16 *);
/* Counts a greeting from peer peer_index. Once the local peer is connected it reports the peer through
   the connect callback; before that it marks the peer to be reported later. */
s32 net_session_on_greeting(Conn_21c *session, u16 peer_index) {
    u16 local_index = 0xFFFE;
    s32 local_state = 0;
    func_01EB9880(session, &local_state, &local_index);
    session->f19E++;
    if (local_state == 8 || local_state == 9) {
        session->f1FC(peer_index, 0, session->f218);
    } else {
        session->slots[peer_index].f1C = 1;
    }
    return 0;
}
