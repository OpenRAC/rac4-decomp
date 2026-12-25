/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x460]; s32 f460; char _p464[0x10]; s32 f474; } Sess;
typedef struct { char _p0[0x14]; s32 (*f14)(s32, u16 *); s32 (*f18)(s32, u16 *); } Api;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern Api *net_transport_api;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern s32 func_01ED2488(Sess *, s32);

/* Message handler that acts only on the channel server: a nonzero flag sends the local details
   to client `client`, a zero flag sends it message 0x24. Returns the 1 byte read, or an error code. */
s32 func_01ED2CA0(Sess *conn, s32 unused, s32 client, u8 *message) {
    u16 local_id;
    u16 server_id;
    u8 flag;
    Req_40 q;
    Res_30 res;
    s32 r;

    local_id = 0xFFFE;
    server_id = 0xFFFE;
    net_transport_api->f14(conn->f474, &local_id);
    net_transport_api->f18(conn->f474, &server_id);

    if (local_id != 0xFFFE && local_id == server_id) {
        if (*message != 0) {
            r = func_01ED2488(conn, client);
            if (r != 0) {
                return r;
            }
        } else {
            flag = 0;
            libc_memset(&q, 0, 0x40);
            q.f4 = 0x50;
            q.fC = client;
            q.f34 = conn->f460;
            q.f8 = 0x24;
            q.f38 = 1;
            q.f3C = (s32)&flag;
            q.obj = conn;
            r = dme_route_message(&q, &res, 0);
            if (r != 0) {
                return r;
            }
        }
    }
    return 1;
}
