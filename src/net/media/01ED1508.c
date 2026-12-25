/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern void *net_media_get_session();
extern s32 net_transport_api[];

/* Calls a transport function with the connection and the transport member id of client `client`.
   Returns its mapped result, or 0x17 when there is no media session. */
s32 func_01ED1508(s32 conn, s32 client) {
    s32 media;
    s32 result;
    s32 idx;

    idx = client;
    media = (s32)net_media_get_session();
    result = 0x17;
    idx = idx << 1;
    if (media != 0) {
        result = dme_map_transport_error(((s32 (*)(s32, s32))*(s32 *)(net_transport_api[0] + 0x2C))(*(s32 *)(conn + 0x474), *(s32 *)(media + 0x8C) + idx));
    }
    return result;
}
