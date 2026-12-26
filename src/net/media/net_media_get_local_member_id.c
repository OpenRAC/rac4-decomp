/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x14];
    s32 (*get_local_member_id)(s32);
} MediaTransportApi;

extern s32 dme_map_transport_error(s32);
extern MediaTransportApi *net_transport_api;

/* Calls a transport function on the connection's handle. Returns 0x17 without a connection, 0xA
   without a handle, else the mapped result. */
s32 net_media_get_local_member_id(u8 *conn) {
    s32 handle;

    if (conn == NULL) {
        return 0x17;
    }
    handle = *(s32 *)(conn + 0x474);
    if (handle == 0) {
        return 0xA;
    }
    return dme_map_transport_error(net_transport_api->get_local_member_id(handle));
}
