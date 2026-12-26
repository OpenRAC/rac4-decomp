/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 kind;
    s32 id;
    s32 value;
    s32 flag;
    u8 pad10[0x20];
} RequestUs;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} ReplyUs;

typedef struct {
    u8 pad00[0x10];
    s32 id;
} NodeUs;

typedef struct {
    s32 field00;
    u8 address[4];
} AddressUs;

extern void *libc_memset(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);

/* Queues a list of segments for an address and port as command 10 and clears the status. Returns
   the list total, or 0 when it cannot be queued. */
s32 net_queue_datagram_list(s32 arg0, s32 arg1, NodeUs *socket, ReplyUs *segments, s32 *status, AddressUs *address, s32 port) {
    RequestUs request;
    u8 message[0x36];
    u16 netPort;
    u8 *p = message;

    *status = 0;
    libc_memset(&request, 0, sizeof(request));
    request.kind = 10;
    request.id = socket->id;
    request.value = segments->count;
    request.flag = 1;
    __builtin_memcpy(p, &request, sizeof(request));
    p += sizeof(request);
    __builtin_memcpy(p, address->address, 4);
    p += 4;
    netPort = port;
    __builtin_memcpy(p, &netPort, 2);
    return net_queue_record(message, 0x36, segments) ? 0 : segments->count;
}
