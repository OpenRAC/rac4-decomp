/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x474]; s32 transport_handle; } Sess;
typedef struct { char _p0[0x14]; s32 (*get_local_id)(s32, u16 *); s32 (*get_server_id)(s32, u16 *); } Api;
extern Api *net_transport_api;
extern s32 dme_map_transport_error(s32);
extern s32 net_media_send_local_info(Sess *, s32, s32);
/* When the local member is the channel server, sends the local connection details to client `client`
   in message 0x1B. Returns 0 or an error code. */
s32 net_media_send_info_if_server(Sess *conn, s32 client) {
    u16 ids[2];
    s32 error;
    error = dme_map_transport_error(net_transport_api->get_local_id(conn->transport_handle, &ids[0]));
    if (error != 0) {
        return error;
    }
    error = dme_map_transport_error(net_transport_api->get_server_id(conn->transport_handle, &ids[1]));
    if (error != 0) {
        return error;
    }
    if (ids[0] != 0xFFFE && ids[1] == ids[0]) {
        error = net_media_send_local_info(conn, client, 1);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}
