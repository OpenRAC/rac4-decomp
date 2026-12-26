/* cflags: @ee296 -O2 -G0 */
/* The two callers only match when the halfword read is compiled in the same file. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

// Read the big-endian halfword at offset 2 of the record behind packet.
u16 net_packet_get_sequence(u8 *packet) {
    u8 buf[2];

    buf[0] = packet[2];
    buf[1] = packet[3];
    return *(u16 *)buf;
}

typedef struct {
    u8 pad0[4];
    s32 mode;
} NetCtx;

typedef struct {
    u32 state;
    u8 pad4[0x10 - 4];
    s32 peer;
    struct {
        u8 pad0[0xC];
        s32 link;
    } lk;
    u8 pad24[0x5E - 0x24];
    u16 id;
    s32 seq;
    u8 pad64[0x68 - 0x64];
    u16 sum;
    u8 pad6A[0x74 - 0x6A];
    s32 key;
} NetConn;

typedef struct {
    u8 pad0[0x2C];
    s32 (*f2C)(s32, s32, void *);
    u8 pad30[0x34 - 0x30];
    s32 (*verify_key)(s32, s32, void *);
} NetOps;

typedef union {
    u8 b[2];
    u16 v;
} Half;

extern NetOps *net_callbacks[];
extern s32 net_allow_address_rebind;

extern void *libc_memcpy(void *, void *, s32);
extern void net_conn_send_reset(NetCtx *, NetConn *);
extern s32 net_conn_send_ack(NetCtx *, NetConn *, u8 *);
extern s32 net_conn_queue_handshake(NetCtx *, NetConn *);

/* Handles a handshake packet for a connection: records the sender's id and sequence number,
   checks the version bytes, and on the full 0x4A-byte form asks the callbacks to verify the key
   before answering. */
s32 net_connection_on_handshake(NetCtx *endpoint, NetConn *connection, u16 *packet_header, u8 *packet, s32 port) {
    u8 body[0x50];
    struct {
        Half w;
        u16 hl;
        Half len;
    } h;
    s32 result;
    s32 k;
    s32 lnk;
    u8 *p;
    u8 b0;
    u8 b1;

    if ((*packet_header & 0x3FF) == 0) {
        return 0;
    }
    h.w.b[0] = packet[0];
    h.w.b[1] = packet[1];
    h.w.v &= 0xF800;
    if (h.w.v & 0x6000) {
        h.hl = 4;
    } else {
        h.hl = 2;
    }
    p = packet + h.hl;
    h.len.b[0] = packet[0];
    h.len.b[1] = packet[1];
    h.len.v &= 0x7FF;
    if (h.len.v >= 0x4B) {
        return 0xD2F5;
    }
    libc_memcpy(body, p, h.len.v);
    if (connection->id == 0 && (u32)(connection->state - 9) < 2) {
        connection->sum = net_packet_get_sequence(packet);
        connection->seq = *(u16 *)(body + 8);
        connection->id = *packet_header & 0x3FF;
        if (&connection->lk == NULL) {
            lnk = 0;
        } else {
            lnk = connection->lk.link;
        }
        if (lnk == 0) {
            connection->state = 7;
            net_conn_send_reset(endpoint, connection);
            return 0xD2F7;
        }
    }
    if (connection->state == 8) {
        return 0;
    }
    if (connection->id == 0 || connection->sum == 0) {
        connection->sum = net_packet_get_sequence(packet);
        connection->seq = *(u16 *)(body + 8);
        connection->id = *packet_header & 0x3FF;
        if (port != connection->peer && net_allow_address_rebind != 0) {
            connection->peer = port;
        }
    }
    switch (connection->state) {
    case 9:
    case 10:
        if (body[4] >= 3 || body[5] != 0) {
            connection->state = 1;
            net_conn_send_reset(endpoint, connection);
            return 0xD307;
        }
    case 12:
    case 13:
        if (connection->sum == 0) {
            connection->sum = net_packet_get_sequence(packet);
            connection->seq = *(u16 *)(body + 8);
        }
        if ((endpoint->mode != 1 && h.len.v == 0x4A) || (endpoint->mode == 1 && h.len.v == 0xA)) {
            return 0;
        }
        break;
    default:
        connection->state = 2;
        net_conn_send_reset(endpoint, connection);
        return 0;
    }
    if (h.len.v == 0x4A) {
        k = net_callbacks[0]->verify_key(-1, connection->key, body + 10);
        if (k == 0) {
            connection->sum = net_packet_get_sequence(packet);
            if ((result = net_conn_send_ack(endpoint, connection, packet)) == 0) {
                goto zero;
            }
            return result;
        } else if (k > 0) {
            net_callbacks[0]->f2C(-1, connection->key, body + 10);
            connection->sum = net_packet_get_sequence(packet);
            if ((result = net_conn_queue_handshake(endpoint, connection)) == 0) {
                goto zero;
            }
            return result;
        }
        return 0;
    }
    if ((result = net_conn_send_ack(endpoint, connection, packet)) == 0) {
        goto zero;
    }
    return result;
zero:
    return 0;
}

typedef struct PendingPacket PendingPacket;
struct PendingPacket {
    s32 used;
    PendingPacket *next;
    u8 pkt[0x10];
};

typedef struct {
    u8 pad0[0xC];
    PendingPacket *head;
} PendingList;

typedef struct {
    s32 open;
    u8 pad4[0x20];
    PendingList pend;
    u8 pad34[0x32];
    u16 rxSeq;
    u16 ackSeq;
} SequencedConnection;

/* Sets *out_duplicate when the packet's sequence number was already received or is queued, for both the
   reliable and the ordered sequence; returns 2 for a null connection. */
s32 net_connection_check_duplicate(SequencedConnection *connection, u8 *packet, s32 *out_duplicate) {
    u16 h;
    u16 h2;
    u16 sequence;
    u16 last;
    PendingPacket *p;
    s32 ret;
    u8 *q;
    struct { u16 v; } rx;

    ret = 2;
    *out_duplicate = 0;
    if (connection != 0) {
        ((u8 *)&h)[0] = packet[0];
        ((u8 *)&h)[1] = packet[1];
        h &= 0xF800;
        if (connection->open != 0) {
            if (h & 0x4000) {
                sequence = net_packet_get_sequence(packet);
                if (connection->ackSeq >= 0x7FFF) {
                    if (connection->ackSeq - 0x7FFF >= sequence || connection->ackSeq < sequence) {
                        goto search;
                    }
                } else if (connection->ackSeq < sequence && connection->ackSeq + 0x7FFF >= sequence) {
                    goto search;
                }
                *out_duplicate = 1;
                return 0;
            search:
                if (&connection->pend == 0) {
                    p = 0;
                } else {
                    p = connection->pend.head;
                }
                for (; p != 0; p = p->next) {
                    if (p->used == 0) {
                        continue;
                    }
                    q = p->pkt;
                    ((u8 *)&h2)[0] = q[0];
                    ((u8 *)&h2)[1] = q[1];
                    h2 &= 0xF800;
                    if ((h & 0x4000) && (h2 & 0x4000) && sequence == net_packet_get_sequence(q)) {
                        *out_duplicate = 1;
                        break;
                    }
                }
            } else if (h & 0x2000) {
                sequence = net_packet_get_sequence(packet);
                rx.v = connection->rxSeq;
                if ((s16)(rx.v - sequence) >= 0) {
                    *out_duplicate = 1;
                    if ((u16)rx.v < 0x7FFF && (s16)net_packet_get_sequence(packet) < 0) {
                        last = net_packet_get_sequence(packet);
                        *out_duplicate = 0;
                        connection->rxSeq = last;
                    }
                }
            }
        }
        ret = 0;
    }
    return ret;
}
