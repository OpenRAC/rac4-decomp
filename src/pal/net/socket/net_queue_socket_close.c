/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct NetSocket {
    char _p0[0x10];
    s32 id;
    char _p14[4];
    u8 *first;
    u8 *second;
    char _p20[0xC];
    struct NetSocket *next_packet;
    char _p30[4];
    s32 datagram_buffer;
    struct NetSocket *packet_list;
    struct NetSocket *next;
} NetSocket;

extern NetSocket *net_socket_list;
extern NetSocket *net_socket_list_tail;
extern u8 *net_receive_ring;

extern void *libc_memset(void *, s32, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);
extern s32 net_ring_free(void *p);

/* Queues command 4 for the socket, releases its pending packets, unlinks it from the socket list
   and frees it. Returns the queueing status. */
s32 net_queue_socket_close(void *arg0, void *arg1, NetSocket *socket, s32 arg3) {
    s32 request[4];
    s32 response[20];
    NetSocket *n = net_socket_list;
    NetSocket *next;
    s32 status;

    response[17] = 0;
    response[16] = 0;
    libc_memset(request, 0, 12);
    request[0] = 4;
    request[1] = socket->id;
    status = net_queue_record(request, 12, response);
    while (socket->packet_list != 0) {
        net_ring_release(net_receive_ring, socket->packet_list->first, socket->packet_list->second);
        socket->packet_list = socket->packet_list->next_packet;
    }
    if (n->id == socket->id) {
        net_socket_list = n->next;
        if (n->next == 0) {
            net_socket_list_tail = 0;
        }
    } else {
        while (n != 0 && (next = n->next) != 0) {
            if (next->id == socket->id) {
                n->next = next->next;
                if (net_socket_list_tail == next) {
                    net_socket_list_tail = n;
                }
                break;
            }
            n = next;
        }
    }
    if (socket->datagram_buffer != 0) {
        net_ring_free(&socket->datagram_buffer);
    }
    net_ring_free(&socket);
    return status;
}
