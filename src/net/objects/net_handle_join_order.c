/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x1C]; s32 f1C; } Peer;
typedef struct { char _p0[0x400]; Peer *f400; } Sess;
typedef struct { char _p0[0x138]; Sess *f138; } Ctx;
extern Ctx *net_object_context;
extern s32 net_get_host_index(s32 *, Sess *);
extern void dme_send_peer_description(Sess *, s32);
/* Message handler: while a host is known, stores the received join order number in the local
   peer record and broadcasts the local status. Returns the 4 bytes read. */
s32 net_handle_join_order(Sess *conn, s32 a, u32 sender, s32 *message) {
    s32 host_index = 0x100;
    Peer *peer;
    if (conn == 0) {
        return 4;
    }
    if (sender >= 256) {
        return 4;
    }
    if (conn != net_object_context->f138) {
        return 4;
    }
    peer = conn->f400;
    if (peer == 0) {
        return 4;
    }
    if (net_get_host_index(&host_index, conn) != 0) {
        return 4;
    }
    if (host_index != 0x100) {
        peer->f1C = *message;
        dme_send_peer_description(conn, -1);
    }
    return 4;
}
