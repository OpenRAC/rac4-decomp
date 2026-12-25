/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern s32 net_queue_record(void *request, s32 size, void *vectors);
extern s32 net_ring_alloc(s32 a0, s32 a1);
extern s32 net_ring_free(void *p);

typedef struct Node {
    s32 f0;
    u8 f4[0xC];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    struct Node *f24;
    s32 f28;
    u8 f2C[0x8];
    void *f34;
    s32 f38;
    struct Node *f3C;
} Node;

typedef struct {
    u8 f0[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    Node *f18;
    u8 f1C[0x8];
    s32 f24;
} TypeArg3;

typedef struct {
    void *p;
    s32 n;
} TypeIov;

typedef struct {
    TypeIov v[8];
    s32 total;
    s32 count;
} TypeIovList;

extern s32 D_00167EE8[];
extern Node *net_socket_list;
extern Node *D_00167EF0[];

/* Allocates a socket record with a new id and, for buffered sockets, a 0x2000-byte buffer,
   queues the create request and links the record into the socket list. Returns 0, -0x21F when
   out of memory, or the queueing error. */
// Allocate and initialize a request node, register it via `net_queue_record`, and link into `net_socket_list`/D_00167EF0.
s32 net_queue_socket_create(s32 arg0, s32 arg1, Node **out, TypeArg3 *params) {
    TypeIovList vectors;
    Node *socket;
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
        id = D_00167EE8[0];
        socket->f10 = id++;
        socket->f0 = 0;
        D_00167EE8[0] = id;
        socket->f14 = -1;
        socket->f18 = params->fC;
        socket->f1C = params->f10;
        socket->f20 = params->f24;
        socket->f28 = params->f8;
        if (socket->f28 != 0) {
            if (net_ring_alloc((s32)&socket->f34, 0x2000) != 0) {
                error = -0x21F;
                break;
            }
            libc_memset(socket->f34, 0, 0x2000);
        }
        *(Node **)((u8 *)socket + 0x24) = params->f18;
        error = net_queue_record(socket, 0x40, &vectors);
        *out = socket;
        if (D_00167EF0[0] != NULL) {
            D_00167EF0[0]->f3C = socket;
            D_00167EF0[0] = socket;
        } else {
            net_socket_list = socket;
            D_00167EF0[0] = socket;
        }
        break;
    }
    if (error != 0) {
        if (socket != NULL) {
            if (socket->f34 != NULL) {
                net_ring_free(&socket->f34);
            }
            net_ring_free(&socket);
            *out = NULL;
        }
    }
    return error;
}
