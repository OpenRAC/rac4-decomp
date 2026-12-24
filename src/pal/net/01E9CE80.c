/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00149840. */
#include "common.h"

typedef struct {
    s32 type;
    u8 address[4];
    u8 pad08[8];
} AddressRecord;

typedef struct { u8 pad[0x10]; u32 handle; } SendContext;
typedef struct { const void *data; u32 size; } Segment;
typedef struct { Segment segments[8]; u32 total; u32 count; } SegmentList;
typedef struct { u32 command; u32 handle; u32 size; u32 flag; u8 pad10[0x20]; } SendRequest;
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9D828(void *, u32, void *);

s32 func_01E9CE80__pal(void *arg0, void *arg1, void *context, const void *data, u32 size, s32 *status, AddressRecord *address, u32 port, s32 unused) {
    SendContext *ctx = context;
    SendRequest req;
    u8 message[0x36];
    SegmentList list;
    u16 netPort;
    u8 *p = message;

    *status = 0;
    list.count = 0;
    list.total = 0;
    list.segments[list.count].data = data;
    list.segments[list.count].size = size;
    list.total += size;
    list.count++;
    func_0011A518(&req, 0, sizeof(req));
    req.command = 10;
    req.handle = ctx->handle;
    req.size = size;
    req.flag = 1;
    __builtin_memcpy(p, &req, sizeof(req));
    p += sizeof(req);
    __builtin_memcpy(p, address->address, 4);
    p += 4;
    netPort = port;
    __builtin_memcpy(p, &netPort, 2);
    if (func_01E9D828(message, 0x36, &list)) {
        return 0;
    }
    return size;
}
