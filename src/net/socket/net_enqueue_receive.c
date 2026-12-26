/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node {
    u8 pad0[0x4];
    s32 socket_id;
    u8 pad8[0x8];
    s32 id;
    u8 pad14[0x4];
    void *first_span;
    u8 *second_span;
    s32 first_size;
    s32 second_size;
    s32 buffered;
    struct Node *f2C;
    u8 pad30[0x4];
    struct Node *datagram_buffer;
    struct Node *packet_list;
    struct Node *next;
} Node;

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 net_ring_release();
extern Node *net_socket_list[];
extern s32 net_receive_ring[];

/* Delivers a received packet to its socket: copied into the buffer of a buffered socket,
   otherwise appended to its packet list. Releases the ring record unless it was queued. Returns
   0. */
s32 net_enqueue_receive(Node *packet) {
    Node *socket;
    Node *q;
    s32 queued;
    s32 len;
    void *buf;
    u8 *dst;

    socket = net_socket_list[0];
    queued = 0;
    packet->f2C = 0;
    while (socket != 0) {
        if (socket->id == packet->socket_id) {
            if (socket->buffered != 0) {
                socket->f2C = 0;
                q = socket->datagram_buffer;
                libc_memcpy((u8 *)q, (u8 *)packet->first_span, packet->first_size);
                len = packet->first_size;
                buf = socket->datagram_buffer;
                q->first_size = len;
                q->first_span = buf;
                dst = (u8 *)q + len;
                if (packet->second_span != 0) {
                    if (packet->second_size > 0) {
                        libc_memcpy(dst, packet->second_span, packet->second_size);
                        q->first_size += packet->second_size;
                    }
                }
                q->second_span = 0;
                q->second_size = 0;
                q->f2C = 0;
            } else {
                if (socket->packet_list == 0) {
                    socket->packet_list = packet;
                } else {
                    q = socket->packet_list;
                    while (q != 0) {
                        if (q->f2C == 0) {
                            q->f2C = packet;
                            break;
                        }
                        q = q->f2C;
                    }
                }
                queued = 1;
            }
            socket = 0;
        } else {
            socket = socket->next;
        }
    }
    if (queued == 0) {
        net_ring_release(net_receive_ring[0], packet->first_span, packet->second_span);
    }
    return 0;
}
