/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; u32 f10; } Chan;
typedef struct { char _p0[0x474]; s32 f474; } Sess;
typedef struct { s32 f0; Sess *f4; u32 f8; s32 fC; } Req;
typedef struct { char _p0[0x6C]; s32 (*f6C)(s32, u8, u16, s32); } Api;
extern Api *net_transport_api;
extern Chan *net_media_get_session(Sess *, s32);
extern s32 dme_map_transport_error(s32);
/* Sets a mode (3 when the request's value is nonzero, else 0) for one transport member on every
   media channel. Returns 0 or the first error. */
s32 func_01ED02D8(Req *request, s32 unused_arg) {
    Sess *conn;
    Chan *media;
    s32 mode;
    u32 channel;
    if (request == 0) {
        return 0x17;
    }
    if (request->f8 >= 256) {
        return 0x17;
    }
    conn = request->f4;
    media = net_media_get_session(conn, unused_arg);
    if (media == 0) {
        return 0x17;
    }
    mode = 3;
    if (request->fC == 0) {
        mode = 0;
    }
    for (channel = 0; channel < media->f10; channel++) {
        s32 r = dme_map_transport_error(net_transport_api->f6C(conn->f474, channel, request->f8, mode));
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
