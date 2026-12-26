/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; u32 f10; u32 f14; char _p18[0x60]; u8 f78; } Chan;
typedef struct { char _p0[0x474]; s32 f474; } Sess;
typedef struct { char _p0[0x64]; s32 (*f64)(s32, u32); } Api;
extern Api *net_transport_api;
extern Chan *net_media_get_session(Sess *, u32);
extern s32 dme_map_transport_error(s32);
extern u16 *net_media_get_channel_talkers(Sess *, u8);
/* Leaves media channel `channel` if it is the current one and empties that channel's talker slots.
   Returns 0 or an error code. */
s32 net_media_leave_channel(Sess *conn, u32 channel) {
    s32 r = 0;
    Chan *media = net_media_get_session(conn, channel);
    u16 *talkers;
    if (media == 0) {
        return 0x17;
    }
    if (channel >= media->f10) {
        return 0x17;
    }
    if (channel != media->f78) {
        return 0x17;
    }
    if ((u8)channel != 0xFF) {
        r = dme_map_transport_error(net_transport_api->f64(conn->f474, channel));
        if (r == 0) {
            talkers = net_media_get_channel_talkers(conn, media->f78);
            if (talkers != 0) {
                u32 i;
                for (i = r; i < media->f14; i++) {
                    talkers[i] = -2;
                }
            }
            media->f78 = -1;
        }
    }
    return r;
}
