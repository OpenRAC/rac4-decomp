/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[4]; } PeerValueMessage;
typedef struct { char _p[0x14]; s32 peer_value; char _p18[0x38]; } Ent;
typedef struct { char _p0[0x184]; Ent *peers; char _p188[0x7C]; void (*peer_value_callback)(s32, s32, s32); char _p208[0x10]; s32 callback_context; } Obj;
/* Stores the value byte of a peer's message and passes it to the session's callback. */
s32 net_session_on_peer_value(Obj *session, u16 peer_index, PeerValueMessage *message) {
    PeerValueMessage s = *message;
    s32 context = session->callback_context;
    session->peers[peer_index].peer_value = s.b[2];
    session->peer_value_callback(peer_index, s.b[2], context);
    return 0;
}
