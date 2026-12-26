/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} PeerId;

typedef union {
    u64 raw;
    PeerId pair;
} IdSlot;

typedef struct {
    void *data;
    s32 length;
} Chunk;

typedef struct {
    Chunk chunks[8];
    s32 type;
    s32 count;
} Message;

typedef struct {
    s32 socket;
    u8 pad04[0x54];
    u8 *buffer;
    u8 pad5C[0x10];
    u32 limit;
} NetEndpoint;

typedef struct {
    union {
        u16 h;
        u8 b[2];
    } u;
    u16 size;
    s32 extra;
} Header;

typedef struct {
    IdSlot id;
    Header header;
} Request;

extern s32 rt_address_is_empty(PeerId);
extern s32 rt_socket_send_to(s32, PeerId, s32, u8 *, s32, s32 *);
extern void *libc_memcpy(u8 *, void *, s32);

/* Builds a message from its chunks behind a 2 byte header and sends it to the given id. */
s32 net_endpoint_send_datagram(NetEndpoint *conn, u64 id, s32 target, Message *message) {
    Request request;
    u8 *buffer;
    u8 *p;
    u8 *dst;
    s32 i;
    s32 length;

    request.id.raw = id;
    request.header.extra = 0;
    if (conn == NULL) {
        return 0xD2F2;
    }
    if (rt_address_is_empty(request.id.pair) != 0) {
        return 2;
    }
    if (target == 0) {
        return 2;
    }
    if (message == NULL || message->type == 0 || conn->limit < message->type) {
        return 2;
    }
    buffer = conn->buffer;
    *(u16 *)buffer = 0x81C3;
    p = buffer + 2;
    *(u16 *)p = message->type & 0x7FF;
    request.header.u.b[0] = p[0];
    request.header.u.b[1] = p[1];
    request.header.u.h &= 0xF800;
    if (request.header.u.h & 0x6000) {
        request.header.size = 4;
    } else {
        request.header.size = 2;
    }
    *(u16 *)(p + 2) = 0;
    dst = buffer + request.header.size + 2;
    for (i = message->count - 1; i >= 0; i--) {
        if (message->chunks[i].data != NULL && message->chunks[i].length != 0) {
            libc_memcpy(dst, message->chunks[i].data, message->chunks[i].length);
            dst += message->chunks[i].length;
        }
    }
    length = request.header.size + message->type + 2;
    return rt_socket_send_to(conn->socket, request.id.pair, target, conn->buffer, length, &request.header.extra);
}
