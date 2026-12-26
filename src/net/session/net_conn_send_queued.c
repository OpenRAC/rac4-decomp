/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b0; u8 b1; } Bytes2;
typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 head; u16 headSize; u16 len; u16 flags; u16 size; u32 now; } Info;
typedef struct { s32 a; s32 b; } __attribute__((packed)) Address;
typedef struct Packet {
    u8 tries;
    u8 pad1[3];
    s32 send_clock[2];
    u16 flags;
    u16 padE;
    u8 data[4];
} Packet;
typedef struct Node {
    s32 f0;
    struct Node *next;
    Packet packet;
} Node;
typedef struct Queue {
    u8 pad0[0xC];
    Node *head;
} Queue;
typedef struct Conn {
    s32 f0;
    s32 f4;
    Address address;
    s32 f10;
    Queue queue;
    u8 pad24[0x18];
    s32 send_clock[7];
    s32 resend_interval_ms;
    u16 peer_id;
    u16 f5E;
    u8 pad60[0xC];
    s32 urgent_queued;
    s32 f70;
    s32 f74;
    u8 pad78[0xC];
    u16 *ack_data;
} Conn;
typedef struct Ctx {
    void *socket;
    s32 mode;
    u8 pad8[0x68];
    u32 send_interval_ms;
} Ctx;
typedef struct Table {
    u8 pad0[0x3C];
    u32 (*compute_checksum)(s32, s32, u8 *, s32);
} Table;

extern s32 rt_socket_send_list_to(void *, Address, s32, IovList *, s32 *);
extern s32 net_clock_get(void *);
extern s32 net_clock_read(void *);
extern s32 net_clock_elapsed_ms(void *, u32 *);
extern s32 net_packet_get_checksum(Node *, u32 *);
extern s32 net_packet_set_checksum(Node *, u32);
extern void net_queue_remove_sent(Queue *, IovList *);
extern Table *net_callbacks;

#define ADD(list, data_, size_)                     \
    (list).v[(list).count].p = (data_);             \
    (list).v[(list).count].n = (size_);             \
    (list).total += (size_);                        \
    (list).count++

#define PUSH(list, data_, size_)                    \
    if ((list).count < 8) {                         \
        ADD(list, data_, size_);                    \
    }

/* Reads the flag halfword a packet or its payload starts with. */
static inline u16 flags_of(void *header) {
    return *(u16 *)header;
}

/* The bytes an acknowledgement list takes: its count and that many numbers. */
static inline s32 ack_size(u16 *acks) {
    return acks[0] * 2 + 2;
}

/* The datagram's first halfword: the connection's own number. */
static inline u16 lead_of(Conn *conn) {
    return conn->f5E & 0x3FF;
}

/* The packet a queue entry holds. */
static inline Packet *packet_of(Node *node) {
    return node ? &node->packet : NULL;
}

/* Sends what waits in a connection's queue: gathers the packets that fit into one datagram, sends it when it is full and keeps count of what needs an answer. */
s32 net_conn_send_queued(Ctx *ctx, Conn *conn) {
    IovList list;
    IovList sent;
    u8 *data;
    u8 *body;
    Info info;
    u16 flags;
    u32 age;
    u32 sum;
    s32 done;
    s32 *timer;
    Node *node;
    Packet *packet;
    s32 again;
    s32 size;
    s32 ret;

    info.len = 0;
    sum = 0;
    done = 0;
    timer = conn->send_clock;
    sent.count = 0;
    sent.total = 0;
    flags = lead_of(conn);
    net_clock_elapsed_ms(timer, &info.now);
    if (!(ctx->send_interval_ms < info.now) && conn->urgent_queued == 0) {
        return 0;
    }
    if (conn->ack_data == NULL) {
        return 3;
    }
    node = &conn->queue ? conn->queue.head : NULL;
    if (conn->ack_data[0] != 0) {
        flags |= 0x4000;
    }
    list.count = 0;
    list.total = 0;
    ADD(list, &flags, 2);
    if (conn->ack_data[0] != 0) {
        PUSH(list, conn->ack_data, ack_size(conn->ack_data));
    }
    while (node != NULL) {
        packet = node->f0 != 0 ? packet_of(node) : NULL;
        if (packet != NULL) {
            again = 0;
            if (packet->tries != 0) {
                net_clock_elapsed_ms(packet->send_clock, &age);
                again = 1;
                if (!(conn->resend_interval_ms * packet->tries < age)) {
                    goto next;
                }
            }
            flags |= packet->flags;
            data = (node ? (u8 *)&node->packet : NULL) + 0x10;
            ((Bytes2 *)&info.head)->b0 = data[0];
            ((Bytes2 *)&info.head)->b1 = data[1];
            info.head &= 0xF800;
            if (info.head & 0x6000) {
                info.headSize = 4;
            } else {
                info.headSize = 2;
            }
            body = data + info.headSize;
            ((Bytes2 *)&info.len)->b0 = data[0];
            ((Bytes2 *)&info.len)->b1 = data[1];
            info.len &= 0x7FF;
            ((Bytes2 *)&info.flags)->b0 = data[0];
            ((Bytes2 *)&info.flags)->b1 = data[1];
            info.flags &= 0xF800;
            if (info.flags & 0x6000) {
                info.size = 4;
            } else {
                info.size = 2;
            }
            net_packet_get_checksum(node, &sum);
            if (flags_of(data) & 0x8000) {
                if (sum == 0 && ctx->mode == 1) {
                    if (flags_of(&packet->flags) & 0x800) {
                        sum = net_callbacks->compute_checksum(-1, 0xFFFD, body + 10, info.len - 10);
                    } else if (info.len != 0) {
                        sum = net_callbacks->compute_checksum(-1, conn->f74, body, info.len);
                    }
                    if (sum != 0) {
                        net_packet_set_checksum(node, sum);
                    }
                }
            }
            size = info.size + info.len;
            if (sum != 0) {
                size += 4;
            }
            if (!(list.count < 8) || !(flags_of(&packet->flags) & 0x8000) || (u32)(list.total + size) >= 0x5A8) {
                ret = rt_socket_send_list_to(ctx->socket, conn->address, conn->f10, &list, &done);
                if (ret != 0) {
                    goto failed;
                }
                if (done == 0) {
                    return 0;
                }
                conn->ack_data[0] = 0;
                net_queue_remove_sent(&conn->queue, &sent);
                list.count = 0;
                list.total = 0;
                flags = lead_of(conn);
                flags |= flags_of(&packet->flags);
                ADD(list, &flags, 2);
                PUSH(list, data, size);
            } else {
                ADD(list, data, size);
            }
            if (flags_of(data) & 0x4000) {
                net_clock_get(packet->send_clock);
                if (packet->tries == 0) {
                    packet->tries = 2;
                } else {
                    packet->tries++;
                }
            } else {
                PUSH(sent, node, 1);
            }
            if (!again && (flags_of(data) & 0x1000)) {
                conn->urgent_queued--;
            }
            net_clock_read(timer);
        }
    next:
        node = node->next;
    }
    if (list.count > 1) {
        ret = rt_socket_send_list_to(ctx->socket, conn->address, conn->f10, &list, &done);
        if (ret != 0) {
        failed:
            if (ret == 0xCF2B || ret == 0xCF2C) {
                ret = 0;
            }
            return ret;
        }
        if (done == 0) {
            return 0;
        }
        net_queue_remove_sent(&conn->queue, &sent);
        conn->ack_data[0] = 0;
    }
    return 0;
}
