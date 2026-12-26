/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 v[2]; } __attribute__((packed)) Half;

typedef struct {
    Half a;
    Half b;
} Name;

typedef struct {
    u8 pad0[0x8];
    Name name;
    s32 f18;
    s32 f1C;
} Msg;

typedef struct {
    Name name;
    s32 first;
    s32 second;
} Request;

typedef struct {
    u8 pad0[0x78];
    u8 id;
} Channel;

typedef struct {
    u8 pad0[0x474];
    void *transport_handle;
} Obj;

typedef struct {
    u8 pad0[0x34];
    s32 (*connect_to_peer)(void *, Request *, void *);
    u8 pad38[0x28];
    void (*close_channel)(void *, s32);
} Api;

extern Api *net_transport_api;
extern Channel *net_media_get_session(Obj *);
extern s32 dme_map_transport_error(s32);
extern s32 net_media_send_local_info(Obj *, u32, s32);
extern void dme_on_peer_ready(void);

/* Sends the message's name and two words over the session, closing its channel if one is open. */
s32 net_media_handle_server_info(Obj *obj, s32 unused, u32 size, Msg *msg)
{
    Channel *channel;
    Request request;

    if (obj == NULL) {
        return -1;
    }
    if (size >= 0x100) {
        return -1;
    }
    channel = net_media_get_session(obj);
    if (channel == NULL) {
        return -1;
    }
    request.name.a = msg->name.a;
    request.name.b = msg->name.b;
    request.first = msg->f18;
    request.second = msg->f1C;
    dme_map_transport_error(net_transport_api->connect_to_peer(obj->transport_handle, &request, dme_on_peer_ready));
    if (channel->id != 0xFF) {
        net_transport_api->close_channel(obj->transport_handle, channel->id);
    }
    net_media_send_local_info(obj, size, 0);
    return 0x24;
}
