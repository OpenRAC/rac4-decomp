/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[4]; } B4;
typedef struct { char _p[0x14]; s32 f14; char _p18[0x38]; } Ent;
typedef struct { char _p0[0x184]; Ent *ents; char _p188[0x7C]; void (*cb)(s32, s32, s32); char _p208[0x10]; s32 f218; } Obj;
/* Stores the value byte of a peer's message and passes it to the session's callback. */
s32 net_session_on_peer_value(Obj *session, u16 peer_index, B4 *message) {
    B4 s = *message;
    s32 context = session->f218;
    session->ents[peer_index].f14 = s.b[2];
    session->cb(peer_index, s.b[2], context);
    return 0;
}
