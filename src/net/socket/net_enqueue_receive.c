/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x8];
    s32 f10;
    u8 pad14[0x4];
    void *f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    struct Node *f2C;
    u8 pad30[0x4];
    struct Node *f34;
    struct Node *f38;
    struct Node *f3C;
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
        if (socket->f10 == packet->f4) {
            if (socket->f28 != 0) {
                socket->f2C = 0;
                q = socket->f34;
                libc_memcpy((u8 *)q, (u8 *)packet->f18, packet->f20);
                len = packet->f20;
                buf = socket->f34;
                q->f20 = len;
                q->f18 = buf;
                dst = (u8 *)q + len;
                if (packet->f1C != 0) {
                    if (packet->f24 > 0) {
                        libc_memcpy(dst, packet->f1C, packet->f24);
                        q->f20 += packet->f24;
                    }
                }
                q->f1C = 0;
                q->f24 = 0;
                q->f2C = 0;
            } else {
                if (socket->f38 == 0) {
                    socket->f38 = packet;
                } else {
                    q = socket->f38;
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
            socket = socket->f3C;
        }
    }
    if (queued == 0) {
        net_ring_release(net_receive_ring[0], packet->f18, packet->f1C);
    }
    return 0;
}
