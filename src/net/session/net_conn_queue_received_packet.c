/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 payload_length; u16 length_flags; u16 header_size; u16 packet_flags; u16 queued_flags; u16 fA; s32 fC; } Type1;
typedef struct ReceiveQueueNode { s32 f0; struct ReceiveQueueNode *next; u8 packet_bytes[1]; } ReceiveQueueNode;
extern void *net_queue_insert_after(void *, s32, void *);
extern void *net_queue_push_front(void *arg0, void *arg1);
extern void *net_queue_last(void *arg0);
extern u16 net_packet_get_sequence(u8 *a0);
extern s32 net_conn_send_ack(s32 arg0, s32 arg1, s32 arg2);
extern s32 net_connection_check_duplicate(void *, void *, s32 *);

/* Files an incoming packet on the connection's receive queue at +0x24, keeping sequenced packets
   in sequence order, and acknowledges it. Packets are dropped while the queue has less than
   0x5AB bytes free. */
s32 net_conn_queue_received_packet(s32 transport, u8 *packet, u8 *connection, s32 tag) {
    IovList l;
    Type1 h;
    s32 duplicate;
    s32 result;
    ReceiveQueueNode *entry;
    ReceiveQueueNode *previous_entry;
    s32 done;
    u16 sequence;
    u8 *e;
    void *r;
    s32 d;

    previous_entry = NULL;
    done = 0;
    h.fC = tag;
    ((u8 *)&h.length_flags)[0] = packet[0];
    ((u8 *)&h.length_flags)[1] = packet[1];
    ((u8 *)&h.payload_length)[0] = packet[0];
    ((u8 *)&h.payload_length)[1] = packet[1];
    h.length_flags &= 0xF800;
    duplicate = 0;
    h.payload_length &= 0x7FF;
    if (h.length_flags & 0x6000) {
        h.header_size = 4;
    } else {
        h.header_size = 2;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &h.fC;
    l.v[l.count].n = 4;
    l.total += 4;
    l.count++;
    if (l.count < 8) {
        l.v[l.count].p = packet;
        l.v[l.count].n = h.header_size + h.payload_length;
        l.total += h.header_size + h.payload_length;
        l.count++;
    }
    result = net_connection_check_duplicate(connection, packet, &duplicate);
    ((u8 *)&h.packet_flags)[0] = packet[0];
    ((u8 *)&h.packet_flags)[1] = packet[1];
    h.packet_flags &= 0xF800;
    if (duplicate == 0) {
        if (h.packet_flags & 0x4000) {
            entry = NULL;
            sequence = net_packet_get_sequence(packet);
            if (connection + 0x24 != NULL) {
                entry = *(ReceiveQueueNode **)(connection + 0x30);
            }
            for (; entry != NULL; entry = entry->next) {
                if (entry->f0 == 0) {
                    continue;
                }
                e = entry ? entry->packet_bytes : NULL;
                ((u8 *)&h.queued_flags)[0] = e[0];
                ((u8 *)&h.queued_flags)[1] = e[1];
                h.queued_flags &= 0xF800;
                d = net_packet_get_sequence(e) - sequence;
                if (!(h.queued_flags & 0x4000)) {
                    continue;
                }
                if ((s16)d > 0) {
                    if (previous_entry != NULL) {
                        if ((u32)(*(s32 *)(connection + 0x24) - *(s32 *)(connection + 0x28)) < 0x5AB) {
                            goto out;
                        }
                        r = net_queue_insert_after(connection + 0x24, (s32)previous_entry, &l);
                        if (r != 0) {
                            return (s32)r;
                        }
                    } else {
                        if (sequence != *(u16 *)(connection + 0x68) + 1 &&
                            (u32)(*(s32 *)(connection + 0x24) - *(s32 *)(connection + 0x28)) < 0x5AB) {
                            goto out;
                        }
                        r = net_queue_push_front(connection + 0x24, &l);
                        if (r != 0) {
                            return (s32)r;
                        }
                    }
                    done = 1;
                    break;
                }
                previous_entry = entry;
            }
            if (done == 0) {
                if ((u32)(*(s32 *)(connection + 0x24) - *(s32 *)(connection + 0x28)) < 0x5AB) {
                    goto out;
                }
                r = net_queue_insert_after(connection + 0x24, (s32)net_queue_last(connection + 0x24), &l);
                if (r != 0) {
                    return (s32)r;
                }
            }
            result = net_conn_send_ack(transport, (s32)connection, (s32)packet);
        } else {
            if ((u32)(*(s32 *)(connection + 0x24) - *(s32 *)(connection + 0x28)) < 0x5AB) {
                goto out;
            }
            if (h.packet_flags & 0x2000) {
                *(u16 *)(connection + 0x66) = net_packet_get_sequence(packet);
                if (*(u16 *)(connection + 0x66) == 0xFFFF) {
                    *(u16 *)(connection + 0x66) = 0;
                }
            }
            r = net_queue_insert_after(connection + 0x24, (s32)net_queue_last(connection + 0x24), &l);
            if (r != 0) {
                return (s32)r;
            }
        }
    } else if (h.packet_flags & 0x4000) {
        result = net_conn_send_ack(transport, (s32)connection, (s32)packet);
    }
out:
    return result;
}
