/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x20]; s32 f20; char _p24[0x2C]; } Row;
typedef struct {
    char _p0[0x184];
    Row *f184;
    char _p188[0x14];
    u16 f19C;
    char _p19E[2];
    u16 f1A0;
    char _p1A2[0x22];
    s32 f1C4;
    char _p1C8[0x4C];
    void (*f214)(s32, s32, s32);
    s32 f218;
} Type1;

extern void func_01EB9880(Type1 *, s32 *, u16 *);

/* In state 8 or 9, marks row peer_index done and counts it off; when none is left, notifies the callback and clears every row's mark. */
s32 net_session_on_peer_ready_reply(Type1 *session, u16 peer_index) {
    u16 local_index;
    s32 local_state;
    u32 i;

    local_state = 0;
    local_index = 0xFFFE;
    func_01EB9880(session, &local_state, &local_index);
    if ((u32)(local_state - 8) < 2) {
        session->f184[peer_index].f20 = 1;
        session->f1A0--;
        if (session->f1A0 == 0) {
            session->f214(1, 1, session->f218);
            session->f1C4 = 1;
            for (i = 0; i < session->f19C; i++) {
                session->f184[i].f20 = 0;
            }
        }
    }
    return 0;
}
