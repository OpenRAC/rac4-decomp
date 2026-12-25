/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
#include "common.h"

#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Msg_0C;
typedef struct { u8 b[4]; } Addr;
typedef struct { s8 b[2]; } Pair;

typedef struct {
    char _p0[0x30];
    Addr f30;
    Pair f34;
} Type3;

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x18];
    u8 *first;
    u8 *second;
    s32 f20;
    char _p24[0x8];
    Type2 *f2C;
};

typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x14];
    s32 f28;
    s32 f2C;
    char _p30[0x4];
    Type2 *f34;
    Type2 *f38;
} Type1;

typedef struct {
    char _p0[0x4];
    Addr f4;
    char _p8[0x8];
} Type4;

extern u8 *net_receive_ring;
extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);

/* Pops the next queued endpoint if there is one, writing its address and port. For a buffered
   socket with nothing pending it queues request 0x10 once. */
s32 net_pop_endpoint(s32 a, s32 b, Type1 *socket, Pair *port, Type4 *address)
{
    Msg_0C m;
    NetTransferList l;
    Type2 *packet;
    s32 status;

    status = 0;
    libc_memset(address, 0, 0x10);
    if (socket->f28 != 0) {
        packet = socket->f34;
    } else {
        packet = socket->f38;
    }
    if (packet != NULL) {
        address->f4 = ((Type3 *)packet->first)->f30;
        *port = ((Type3 *)packet->first)->f34;
        if (socket->f28 != 0) {
            libc_memset(socket->f34, 0, 0x30);
        } else {
            net_ring_release(net_receive_ring, packet->first, packet->second);
            socket->f38 = socket->f38->f2C;
        }
    }
    if (socket->f28 != 0) {
        packet = socket->f34;
        if (socket->f2C == 0 && packet->first == NULL && packet->f20 == 0) {
            m.f0 = 0x10;
            m.f4 = socket->f10;
            l.count = 0;
            l.total = 0;
            status = net_queue_record(&m, sizeof(m), &l);
            if (status == 0) {
                socket->f2C = 1;
            }
        }
    }
    return status;
}
