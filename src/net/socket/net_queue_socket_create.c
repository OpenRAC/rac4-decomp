/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern s32 net_queue_record(void *request, s32 size, void *vectors);
extern s32 net_ring_alloc(s32 a0, s32 a1);
extern s32 net_ring_free(void *p);

typedef struct NetSocket {
    s32 f0;
    u8 f4[0xC];
    s32 id;
    s32 handle;
    s32 f18;
    s32 local_port;
    s32 remote_port;
    struct NetSocket *f24;
    s32 buffered;
    u8 f2C[0x8];
    void *datagram_buffer;
    s32 f38;
    struct NetSocket *next;
} NetSocket;

typedef struct {
    u8 f0[0x8];
    s32 buffered;
    s32 fC;
    s32 local_port;
    s32 f14;
    NetSocket *f18;
    u8 f1C[0x8];
    s32 remote_port;
} SocketParams;

typedef struct {
    void *p;
    s32 n;
} TypeIov;

typedef struct {
    TypeIov v[8];
    s32 total;
    s32 count;
} TypeIovList;

extern s32 net_queue_socket_id[];
extern NetSocket *net_socket_list;
extern NetSocket *net_socket_list_tail[];

/* Allocates a socket record with a new id and, for buffered sockets, a 0x2000-byte buffer,
   queues the create request and links the record into the socket list. Returns 0, -0x21F when
   out of memory, or the queueing error. */
// Allocate and initialize a request node, register it via `net_queue_record`, and link into `net_socket_list`/D_00167EF0.
s32 net_queue_socket_create(s32 arg0, s32 arg1, NetSocket **out, SocketParams *params) {
    TypeIovList vectors;
    NetSocket *socket;
    s32 error;

    socket = NULL;
    *out = NULL;
    for (;;) {
        s32 id;

        vectors.count = 0;
        vectors.total = 0;
        if (net_ring_alloc((s32)&socket, 0x40) != 0) {
            error = -0x21F;
            break;
        }
        libc_memset(socket, 0, 0x40);
        id = net_queue_socket_id[0];
        socket->id = id++;
        socket->f0 = 0;
        net_queue_socket_id[0] = id;
        socket->handle = -1;
        socket->f18 = params->fC;
        socket->local_port = params->local_port;
        socket->remote_port = params->remote_port;
        socket->buffered = params->buffered;
        if (socket->buffered != 0) {
            if (net_ring_alloc((s32)&socket->datagram_buffer, 0x2000) != 0) {
                error = -0x21F;
                break;
            }
            libc_memset(socket->datagram_buffer, 0, 0x2000);
        }
        *(NetSocket **)((u8 *)socket + 0x24) = params->f18;
        error = net_queue_record(socket, 0x40, &vectors);
        *out = socket;
        if (net_socket_list_tail[0] != NULL) {
            net_socket_list_tail[0]->next = socket;
            net_socket_list_tail[0] = socket;
        } else {
            net_socket_list = socket;
            net_socket_list_tail[0] = socket;
        }
        break;
    }
    if (error != 0) {
        if (socket != NULL) {
            if (socket->datagram_buffer != NULL) {
                net_ring_free(&socket->datagram_buffer);
            }
            net_ring_free(&socket);
            *out = NULL;
        }
    }
    return error;
}
