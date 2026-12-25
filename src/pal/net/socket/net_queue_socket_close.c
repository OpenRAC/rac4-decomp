/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Node {
    char _p0[0x10];
    s32 f10;
    char _p14[4];
    u8 *first;
    u8 *second;
    char _p20[0xC];
    struct Node *f2C;
    char _p30[4];
    s32 f34;
    struct Node *f38;
    struct Node *f3C;
} Node;

extern Node *net_socket_list;
extern Node *D_00167F70__pal;
extern u8 *net_receive_ring;

extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);
extern s32 net_ring_free(void *p);

/* Queues command 4 for the socket, releases its pending packets, unlinks it from the socket list
   and frees it. Returns the queueing status. */
s32 net_queue_socket_close(void *arg0, void *arg1, Node *socket, s32 arg3) {
    s32 request[4];
    s32 response[20];
    Node *n = net_socket_list;
    Node *next;
    s32 status;

    response[17] = 0;
    response[16] = 0;
    libc_memset(request, 0, 12);
    request[0] = 4;
    request[1] = socket->f10;
    status = net_queue_record(request, 12, response);
    while (socket->f38 != 0) {
        net_ring_release(net_receive_ring, socket->f38->first, socket->f38->second);
        socket->f38 = socket->f38->f2C;
    }
    if (n->f10 == socket->f10) {
        net_socket_list = n->f3C;
        if (n->f3C == 0) {
            D_00167F70__pal = 0;
        }
    } else {
        while (n != 0 && (next = n->f3C) != 0) {
            if (next->f10 == socket->f10) {
                n->f3C = next->f3C;
                if (D_00167F70__pal == next) {
                    D_00167F70__pal = n;
                }
                break;
            }
            n = next;
        }
    }
    if (socket->f34 != 0) {
        net_ring_free(&socket->f34);
    }
    net_ring_free(&socket);
    return status;
}
