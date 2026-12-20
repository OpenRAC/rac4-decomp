/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00149998. */
#include "common.h"

typedef struct {
    s32 kind;
    s32 id;
    s32 value;
    s32 flag;
    u8 pad10[0x20];
} Request;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} Reply;

typedef struct {
    u8 pad00[0x10];
    s32 id;
} Node;

typedef struct {
    s32 field00;
    u8 address[4];
} Address;

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9D828(void *, u32, void *);

s32 func_01E9D188(s32 arg0, s32 arg1, Node *node, u16 port, Address *address) {
    Request request;
    u8 message[0x36];
    Reply reply;
    u16 netPort;
    u8 *p = message;

    netPort = 0;
    reply.status = 0;
    reply.count = 0;
    func_0011A518(&request, 0, sizeof(request));
    request.kind = 12;
    request.id = node->id;
    request.value = 0;
    request.flag = 1;
    __builtin_memcpy(p, &request, sizeof(request));
    p += sizeof(request);
    __builtin_memcpy(p, address->address, 4);
    p += 4;
    netPort = port;
    __builtin_memcpy(p, &netPort, 2);
    return func_01E9D828(message, 0x36, &reply) == 0;
}
