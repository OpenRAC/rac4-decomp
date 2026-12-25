/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x460]; s32 f460; } Obj_464;
typedef struct { Obj_464 *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_map_transport_error(s32);
extern s32 dme_lock();
extern s32 dme_unlock();
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
/* Sends size bytes of payload on a connection to target, using the delivery kind, group and
   message id. Runs under the DME lock and returns the lock error if taking or releasing it
   fails. */
s32 dme_send_message(s8 kind, Obj_464 *connection, s32 target, s32 group, s32 id, s32 size, s32 payload) {
    Req_40 request;
    Res_30 res;
    s32 r;
    s32 t;
    r = dme_map_transport_error(dme_lock());
    if (r != 0) {
        return r;
    }
    libc_memset(&request, 0, sizeof(request));
    request.f4 = kind;
    request.fC = target;
    request.f34 = connection->f460;
    request.f8 = id;
    request.f38 = size;
    request.f3C = payload;
    request.obj = connection;
    t = dme_route_message(&request, &res, group);
    r = dme_map_transport_error(dme_unlock());
    return r == 0 ? t : r;
}
