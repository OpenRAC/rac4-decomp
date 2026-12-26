/* cflags: @ee296 -O2 -G0 -fno-gcse -fno-strict-aliasing */
#include "common.h"

#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 command; s32 socket_id; s32 f8; } SocketRequest;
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
    char _p24[0x8];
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
extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);

/* Pops the next queued endpoint if there is one, writing its address and port. For a buffered
   socket with nothing pending it queues request 0x10 once. */
s32 net_pop_endpoint(s32 a, s32 b, NetSocket *socket, Pair *port, SocketAddress *address)
{
    SocketRequest m;
    NetTransferList l;
    ReceivedPacket *packet;
    s32 status;

    status = 0;
    libc_memset(address, 0, 0x10);
    if (socket->buffered != 0) {
        packet = socket->datagram_buffer;
    } else {
        packet = socket->packet_list;
    }
    if (packet != NULL) {
        address->address = ((DatagramHeader *)packet->first)->source_address;
        *port = ((DatagramHeader *)packet->first)->source_port;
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
            m.command = 0x10;
            m.socket_id = socket->id;
            l.count = 0;
            l.total = 0;
            status = net_queue_record(&m, sizeof(m), &l);
            if (status == 0) {
                socket->receive_pending = 1;
            }
        }
    }
    return status;
}
