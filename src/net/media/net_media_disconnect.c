/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x78]; u8 current_channel; } MediaSession;
typedef struct { u8 pad[0x474]; s32 transport_handle; } MediaConnection;
typedef struct {
    u8 pad[0x38];
    s32 (*disconnect)(s32);
    u8 pad3C[0x28];
    s32 (*leave_channel)(s32, s32);
} TransportApi;

extern MediaSession *net_media_get_session(MediaConnection *arg0);
extern TransportApi *net_transport_api;

/* Leaves the current media channel and calls the transport's shutdown entry for the connection.
   Returns 0, or 0x17 without a session. */
s32 net_media_disconnect(MediaConnection *conn) {
    MediaSession *media = net_media_get_session(conn);

    if (media == 0)
        return 0x17;
    if (media->current_channel != 0xFF)
        net_transport_api->leave_channel(conn->transport_handle, media->current_channel);
    net_transport_api->disconnect(conn->transport_handle);
    return 0;
}
