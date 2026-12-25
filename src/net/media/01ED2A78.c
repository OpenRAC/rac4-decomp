/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x460]; s32 f460; char _p464[0x10]; s32 f474; } Sess;
typedef struct {
    char _p0[0x10];
    s32 (*f10)(s32, s32, void *, void *);
    s32 (*f14)(s32, void *);
    s32 (*f18)(s32, void *);
    s32 (*f1C)(s32, void *);
} Api;
typedef struct { char _p0[0x78]; u8 f78; } Type2;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
typedef struct {
    u8 flag[8];
    u16 buf[12];
    s32 f20;
    u8 _pad[0xC];
    Req_40 q;
    Res_30 res;
} Frame;

extern Api *net_transport_api;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern s32 dme_map_transport_error(s32);
extern Type2 *net_media_get_session(Sess *);

/* Sends the local member's connection details (channel and addresses) to client `client`, as message
   0x1B when `from_server` is nonzero and 0x18 otherwise. Returns 0 or an error code. */
s32 func_01ED2A78(Sess *conn, s32 client, s32 from_server) {
    Frame frame;
    Type2 *media;
    s32 error;
    s32 message_type;

    if (conn == NULL) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == NULL) {
        return 0x1E;
    }
    error = dme_map_transport_error(net_transport_api->f1C(conn->f474, frame.flag));
    if (error != 0) {
        return error;
    }
    frame.f20 = media->f78;
    error = dme_map_transport_error(net_transport_api->f10(conn->f474, 0, &frame.buf[0], &frame.buf[8]));
    if (error != 0) {
        return error;
    }
    error = dme_map_transport_error(net_transport_api->f10(conn->f474, 1, &frame.buf[4], &frame.buf[10]));
    if (error != 0) {
        return error;
    }
    message_type = (from_server != 0) ? 0x1B : 0x18;
    libc_memset(&frame.q, 0, 0x40);
    frame.q.f4 = 0x50;
    frame.q.fC = client;
    frame.q.f34 = conn->f460;
    frame.q.f8 = message_type;
    frame.q.f38 = 0x24;
    frame.q.obj = conn;
    frame.q.f3C = (s32)frame.flag;
    return dme_route_message(&frame.q, &frame.res, 0);
}
