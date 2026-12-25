/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x1C]; s32 f1C; } Peer;
typedef struct { char _p0[0x400]; Peer *f400; } Sess;
typedef struct { char _p0[0x138]; Sess *f138; } Ctx;
extern Ctx *net_object_context;
extern s32 func_01EC9B08(s32 *, Sess *);
extern void func_01EA0368(Sess *, s32);
/* Message handler: while a host is known, stores the received join order number in the local
   peer record and broadcasts the local status. Returns the 4 bytes read. */
s32 func_01ECEF80(Sess *conn, s32 a, u32 sender, s32 *message) {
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
    if (func_01EC9B08(&host_index, conn) != 0) {
        return 4;
    }
    if (host_index != 0x100) {
        peer->f1C = *message;
        func_01EA0368(conn, -1);
    }
    return 4;
}
