/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; u32 channel_count; } Chan;
typedef struct { char _p0[0x474]; s32 transport_handle; } Sess;
typedef struct { s32 f0; Sess *connection; u32 member_id; s32 fC; } Req;
typedef struct { char _p0[0x6C]; s32 (*set_member_mode)(s32, u8, u16, s32); } Api;
extern Api *net_transport_api;
extern Chan *net_media_get_session(Sess *, s32);
extern s32 dme_map_transport_error(s32);
/* Sets a mode (3 when the request's value is nonzero, else 0) for one transport member on every
   media channel. Returns 0 or the first error. */
s32 net_media_set_member_mode(Req *request, s32 unused_arg) {
    Sess *conn;
    Chan *media;
    s32 mode;
    u32 channel;
    if (request == 0) {
        return 0x17;
    }
    if (request->member_id >= 256) {
        return 0x17;
    }
    conn = request->connection;
    media = net_media_get_session(conn, unused_arg);
    if (media == 0) {
        return 0x17;
    }
    mode = 3;
    if (request->fC == 0) {
        mode = 0;
    }
    for (channel = 0; channel < media->channel_count; channel++) {
        s32 r = dme_map_transport_error(net_transport_api->set_member_mode(conn->transport_handle, channel, request->member_id, mode));
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
