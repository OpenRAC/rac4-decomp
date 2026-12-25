/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
#include "common.h"

#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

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
    s32 f24;
    char _p28[0x4];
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
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);

/* Pops one datagram into buffer up to size, filling in the source address and port, and returns the
   bytes copied. For a buffered socket with nothing pending it queues request 0xF once. */
s32 net_read_datagram(s32 a, s32 b, Type1 *socket, u8 *buffer, s32 size, s32 *out_flags, Type4 *source, Pair *source_port)
{
    Msg_0C m;
    NetTransferList l;
    Type2 *packet;
    s32 copied;
    s32 n;

    copied = 0;
    *out_flags = 0;
    *(s32 *)source_port = 0;
    libc_memset(source, 0, 0x10);
    if (socket->f28 != 0) {
        packet = socket->f34;
    } else {
        packet = socket->f38;
    }
    if (packet != NULL && size > 0) {
        libc_memset(source, 0, 0x10);
        source->f4 = ((Type3 *)packet->first)->f30;
        *source_port = ((Type3 *)packet->first)->f34;
        n = packet->f20 - 0x36;
        if (size < n) {
            n = size;
        }
        libc_memcpy(buffer, packet->first + 0x36, n);
        buffer += n;
        size -= n;
        copied = n;
        if (packet->second != NULL && packet->f24 > 0 && size > 0) {
            n = packet->f24;
            if (size < n) {
                n = size;
            }
            libc_memcpy(buffer, packet->second, n);
            copied += n;
        }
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
            m.f0 = 0xF;
            m.f4 = socket->f10;
            m.f8 = size;
            l.count = 0;
            l.total = 0;
            n = net_queue_record(&m, sizeof(m), &l);
            copied = n;
            if (n == 0) {
                socket->f2C = 1;
            }
        }
    }
    return copied;
}
