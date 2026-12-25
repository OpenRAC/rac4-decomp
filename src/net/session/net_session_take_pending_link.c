/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { A8 addr; s32 port; } Peer_c;
typedef struct { s32 h; s32 f4; s32 f8; } Ent_c;
typedef struct { s32 f0; Ent_c ents[32]; } Ctx_184;
extern s32 net_connection_get_address(s32, s32, A8 *, s32 *);
extern s32 func_01EA8BD0(A8, A8);
/* Looks in the 32 pending links for one with the wanted address and port; hands it out in *out_link
   and frees its entry. */
s32 net_session_take_pending_link(Ctx_184 *session, Peer_c *wanted, s32 *out_link) {
    A8 address;
    s32 port;
    u32 i;
    s32 result;
    for (i = 0; i < 32; i++) {
        if (session->ents[i].h != 0) {
            result = net_connection_get_address(session->f0, session->ents[i].h, &address, &port);
            if (result != 0) {
                return result;
            }
            if (func_01EA8BD0(address, wanted->addr) != 0 && port == wanted->port) {
                *out_link = session->ents[i].h;
                session->ents[i].h = 0;
                return 0;
            }
        }
    }
    return 0;
}
