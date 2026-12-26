/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; u32 channel_count; char _p14[0x78]; u16 *member_ids; } Chan;
typedef struct { char _p0[0x474]; s32 transport_handle; } Sess;
typedef struct { char _p0[0x74]; s32 (*is_member)(s32, u8, u16, s32 *); } Api;
typedef struct { Sess *connection; u32 client; u32 found; s32 channel; } Res;
extern Api *net_transport_api;
extern Chan *net_media_get_session(Sess *, u32);
extern s32 dme_map_transport_error(s32);

/* Fills `result` with whether client `client` is in a media channel and which one. Returns 0 or an error
   code. */
s32 net_media_find_client_channel(Sess *conn, u32 client, Res *result) {
    s32 is_member = 0;
    Chan *media;
    u16 member_id;
    u32 channel;
    if (result == 0) {
        return 0x17;
    }
    result->connection = conn;
    result->client = client;
    result->found = 0;
    result->channel = 0;
    if (client >= 0x100) {
        return 0x17;
    }
    media = net_media_get_session(conn, client);
    if (media == 0) {
        return 0x17;
    }
    member_id = media->member_ids[client];
    for (channel = 0; channel < media->channel_count; channel++) {
        if (dme_map_transport_error(net_transport_api->is_member(conn->transport_handle, channel, member_id, &is_member)) == 0 && is_member != 0) {
            result->found = 1;
            result->channel = channel;
            break;
        }
    }
    return 0;
}
