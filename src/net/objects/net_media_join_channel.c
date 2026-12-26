/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; u32 f10; char _p14[0x64]; u8 f78; } Chan;
typedef struct { char _p0[0x474]; s32 f474; } Sess;
typedef struct { char _p0[0x60]; s32 (*f60)(s32, u8); } Api;
extern Api *net_transport_api;
extern Chan *net_media_get_session(Sess *, u32);
extern void net_media_leave_channel(Sess *, u8);
extern s32 dme_map_transport_error(s32);
/* Joins media channel `channel`, leaving the current one first. Returns 0 or an error code. */
s32 net_media_join_channel(Sess *conn, u32 channel) {
    Chan *media = net_media_get_session(conn, channel);
    s32 r;
    if (media == 0) {
        return 0x17;
    }
    if (channel >= media->f10) {
        return 0x17;
    }
    if (media->f78 == channel) {
        return 0;
    }
    if (media->f78 != 0xFF) {
        net_media_leave_channel(conn, media->f78);
    }
    r = dme_map_transport_error(net_transport_api->f60(conn->f474, channel));
    if (r == 0) {
        media->f78 = channel;
    }
    return r;
}
