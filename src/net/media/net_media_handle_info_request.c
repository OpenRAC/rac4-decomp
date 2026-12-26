/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x460]; s32 client_limit; char _p464[0x10]; s32 transport_handle; } Sess;
typedef struct { char _p0[0x14]; s32 (*get_local_id)(s32, u16 *); s32 (*get_server_id)(s32, u16 *); } Api;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 message_type; s32 target_client; s32 _p10[9]; s32 client_limit; s32 payload_size; s32 payload; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
extern Api *net_transport_api;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern s32 net_media_send_info_if_server(Sess *, s32);

/* Message handler that acts only on the channel server: a nonzero flag sends the local details
   to client `client`, a zero flag sends it message 0x24. Returns the 1 byte read, or an error code. */
s32 net_media_handle_info_request(Sess *conn, s32 unused, s32 client, u8 *message) {
    u16 local_id;
    u16 server_id;
    u8 flag;
    Req_40 q;
    Res_30 res;
    s32 r;

    local_id = 0xFFFE;
    server_id = 0xFFFE;
    net_transport_api->get_local_id(conn->transport_handle, &local_id);
    net_transport_api->get_server_id(conn->transport_handle, &server_id);

    if (local_id != 0xFFFE && local_id == server_id) {
        if (*message != 0) {
            r = net_media_send_info_if_server(conn, client);
            if (r != 0) {
                return r;
            }
        } else {
            flag = 0;
            libc_memset(&q, 0, 0x40);
            q.f4 = 0x50;
            q.target_client = client;
            q.client_limit = conn->client_limit;
            q.message_type = 0x24;
            q.payload_size = 1;
            q.payload = (s32)&flag;
            q.obj = conn;
            r = dme_route_message(&q, &res, 0);
            if (r != 0) {
                return r;
            }
        }
    }
    return 1;
}
