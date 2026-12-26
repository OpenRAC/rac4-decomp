/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_recipient_mask_to_bytes(u8 *, u32 *, u32);
extern s32 dme_map_transport_error(s32);

typedef struct {
    u8 *data;
    u32 size;
} Part;

typedef struct {
    Part part[8];
    u32 total;
    s32 count;
} Parts;

typedef struct {
    s32 status;
    s32 peer;
    u32 names[9];
    s32 nameCount;
} Message;

typedef struct {
    u8 _p0[0x404];
    s32 self;
    u8 _p408[0x68];
    s32 socket;
} Connection;

typedef struct {
    u8 _p0[0x24];
    s32 (*send)(s32, s32, s8, u8 *, u16, s32);
    s32 (*sendList)(s32, s32, s32, u8 *, s8, u8 *, s32, s32);
} Transport;

extern Transport *net_session_api;
extern u8 dme_session_message_buffer[];

/* Gathers the parts into one buffer and sends it to the message's target: a name list, everyone or one peer. */
s32 dme_send_session_message(s8 flags, Connection *conn, Message *msg, Parts *parts)
{
    u8 names[0x20];
    u8 *out;
    s32 peer;
    s32 result;
    s32 reliable;
    s32 i;
    s32 mode;

    out = dme_session_message_buffer;
    peer = msg->peer;
    if (parts->total == 0) {
        return 0x17;
    }
    if (parts->total > 0x200) {
        return 0x1F;
    }
    i = parts->count - 1;
    msg->status = 0;
    for (; i >= 0; i--) {
        if (parts->part[i].data != 0 && parts->part[i].size != 0) {
            libc_memcpy(out, parts->part[i].data, parts->part[i].size);
            out += parts->part[i].size;
        }
    }
    reliable = 0;
    if (flags & 1) {
        reliable = 1;
    }
    if (msg->peer == 0x100) {
        dme_recipient_mask_to_bytes(names, msg->names, msg->nameCount);
        mode = (flags & 0x80) ? 1 : reliable;
        result = net_session_api->sendList(conn->socket, 0, msg->nameCount - 1, names, flags, dme_session_message_buffer, parts->total,
                                      mode);
    } else {
        if (msg->peer == -1) {
            peer = 0xFFFE;
        } else if (msg->peer == 0xFFFF) {
            peer = 0xFFFF;
        } else if (msg->peer == conn->self) {
            return msg->status;
        }
        result = net_session_api->send(conn->socket, peer, flags, dme_session_message_buffer, parts->total, reliable);
    }
    msg->status = dme_map_transport_error(result);
    return result;
}
