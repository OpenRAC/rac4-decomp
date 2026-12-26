/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 v[2]; } __attribute__((packed)) Bytes8;
typedef struct { Bytes8 f0; Bytes8 f8; s32 f10; s32 f14; } Request;
typedef struct { char pad0[8]; Bytes8 f8; Bytes8 f10; s32 f18; s32 f1C; } Packet;
typedef struct { char pad0[0x30]; s32 (*f30)(void *, Request *); } Api;
typedef struct { char pad0[0x474]; void *transport_handle; } Session;

extern s32 net_transport_api[];
extern s32 dme_map_transport_error(s32);

/* Hands the fields of a received packet to the network interface and reports the result; returns the packet's size, or -1 without a session. */
s32 net_media_handle_member_info(Session *session, s32 arg1, u32 size, Packet *packet) {
    Request request;

    if (session == NULL) {
        return -1;
    }
    if (size >= 0x100) {
        return -1;
    }
    request.f0 = packet->f8;
    request.f8 = packet->f10;
    request.f10 = packet->f18;
    request.f14 = packet->f1C;
    dme_map_transport_error(((Api *)net_transport_api[0])->f30(session->transport_handle, &request));
    return 0x24;
}
