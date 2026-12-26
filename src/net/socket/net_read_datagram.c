/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
#include "common.h"

#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 command; s32 socket_id; s32 size; } SocketRequest;
typedef struct { u8 b[4]; } Addr;
typedef struct { s8 b[2]; } Pair;

typedef struct {
    char _p0[0x30];
    Addr source_address;
    Pair source_port;
} DatagramHeader;

typedef struct ReceivedPacket ReceivedPacket;
struct ReceivedPacket {
    char _p0[0x18];
    u8 *first;
    u8 *second;
    s32 first_size;
    s32 second_size;
    char _p28[0x4];
    ReceivedPacket *next;
};

typedef struct {
    char _p0[0x10];
    s32 id;
    char _p14[0x14];
    s32 buffered;
    s32 receive_pending;
    char _p30[0x4];
    ReceivedPacket *datagram_buffer;
    ReceivedPacket *packet_list;
} NetSocket;

typedef struct {
    char _p0[0x4];
    Addr address;
    char _p8[0x8];
} SocketAddress;

extern u8 *net_receive_ring;
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);

/* Pops one datagram into buffer up to size, filling in the source address and port, and returns the
   bytes copied. For a buffered socket with nothing pending it queues request 0xF once. */
s32 net_read_datagram(s32 a, s32 b, NetSocket *socket, u8 *buffer, s32 size, s32 *out_flags, SocketAddress *source, Pair *source_port)
{
    SocketRequest m;
    NetTransferList l;
    ReceivedPacket *packet;
    s32 copied;
    s32 n;

    copied = 0;
    *out_flags = 0;
    *(s32 *)source_port = 0;
    libc_memset(source, 0, 0x10);
    if (socket->buffered != 0) {
        packet = socket->datagram_buffer;
    } else {
        packet = socket->packet_list;
    }
    if (packet != NULL && size > 0) {
        libc_memset(source, 0, 0x10);
        source->address = ((DatagramHeader *)packet->first)->source_address;
        *source_port = ((DatagramHeader *)packet->first)->source_port;
        n = packet->first_size - 0x36;
        if (size < n) {
            n = size;
        }
        libc_memcpy(buffer, packet->first + 0x36, n);
        buffer += n;
        size -= n;
        copied = n;
        if (packet->second != NULL && packet->second_size > 0 && size > 0) {
            n = packet->second_size;
            if (size < n) {
                n = size;
            }
            libc_memcpy(buffer, packet->second, n);
            copied += n;
        }
        if (socket->buffered != 0) {
            libc_memset(socket->datagram_buffer, 0, 0x30);
        } else {
            net_ring_release(net_receive_ring, packet->first, packet->second);
            socket->packet_list = socket->packet_list->next;
        }
    }
    if (socket->buffered != 0) {
        packet = socket->datagram_buffer;
        if (socket->receive_pending == 0 && packet->first == NULL && packet->first_size == 0) {
            m.command = 0xF;
            m.socket_id = socket->id;
            m.size = size;
            l.count = 0;
            l.total = 0;
            n = net_queue_record(&m, sizeof(m), &l);
            copied = n;
            if (n == 0) {
                socket->receive_pending = 1;
            }
        }
    }
    return copied;
}
