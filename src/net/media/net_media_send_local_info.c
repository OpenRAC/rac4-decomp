/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x460]; s32 client_limit; char _p464[0x10]; s32 transport_handle; } Sess;
typedef struct {
    char _p0[0x10];
    s32 (*get_address)(s32, s32, void *, void *);
    s32 (*get_local_id)(s32, void *);
    s32 (*get_server_id)(s32, void *);
    s32 (*get_flags)(s32, void *);
} Api;
typedef struct { char _p0[0x78]; u8 current_channel; } MediaSession;
typedef struct { Sess *obj; s8 f4; char _p5[3]; s32 message_type; s32 target_client; s32 _p10[9]; s32 client_limit; s32 payload_size; s32 payload; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
typedef struct {
    u8 flag[8];
    u16 buf[12];
    s32 channel;
    u8 _pad[0xC];
    Req_40 q;
    Res_30 res;
} Frame;

extern Api *net_transport_api;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_route_message(Req_40 *, Res_30 *, s32);
extern s32 dme_map_transport_error(s32);
extern MediaSession *net_media_get_session(Sess *);

/* Sends the local member's connection details (channel and addresses) to client `client`, as message
   0x1B when `from_server` is nonzero and 0x18 otherwise. Returns 0 or an error code. */
s32 net_media_send_local_info(Sess *conn, s32 client, s32 from_server) {
    Frame frame;
    MediaSession *media;
    s32 error;
    s32 message_type;

    if (conn == NULL) {
        return 0x17;
    }
    media = net_media_get_session(conn);
    if (media == NULL) {
        return 0x1E;
    }
    error = dme_map_transport_error(net_transport_api->get_flags(conn->transport_handle, frame.flag));
    if (error != 0) {
        return error;
    }
    frame.channel = media->current_channel;
    error = dme_map_transport_error(net_transport_api->get_address(conn->transport_handle, 0, &frame.buf[0], &frame.buf[8]));
    if (error != 0) {
        return error;
    }
    error = dme_map_transport_error(net_transport_api->get_address(conn->transport_handle, 1, &frame.buf[4], &frame.buf[10]));
    if (error != 0) {
        return error;
    }
    message_type = (from_server != 0) ? 0x1B : 0x18;
    libc_memset(&frame.q, 0, 0x40);
    frame.q.f4 = 0x50;
    frame.q.target_client = client;
    frame.q.client_limit = conn->client_limit;
    frame.q.message_type = message_type;
    frame.q.payload_size = 0x24;
    frame.q.obj = conn;
    frame.q.payload = (s32)frame.flag;
    return dme_route_message(&frame.q, &frame.res, 0);
}
