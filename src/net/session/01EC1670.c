/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; s32 fC; } Type1;
typedef struct Type2 { s32 f0; struct Type2 *f4; u8 f8[1]; } Type2;
extern void *net_queue_insert_after(void *, s32, void *);
extern void *net_queue_push_front(void *arg0, void *arg1);
extern void *net_queue_last(void *arg0);
extern u16 net_packet_get_sequence(u8 *a0);
extern s32 func_01EC1DB8(s32 arg0, s32 arg1, s32 arg2);
extern s32 net_connection_check_duplicate(void *, void *, s32 *);

/* Files an incoming packet on the connection's receive queue at +0x24, keeping sequenced packets
   in sequence order, and acknowledges it. Packets are dropped while the queue has less than
   0x5AB bytes free. */
s32 func_01EC1670(s32 transport, u8 *packet, u8 *connection, s32 tag) {
    IovList l;
    Type1 h;
    s32 duplicate;
    s32 result;
    Type2 *entry;
    Type2 *previous_entry;
    s32 done;
    u16 sequence;
    u8 *e;
    void *r;
    s32 d;

    previous_entry = NULL;
    done = 0;
    h.fC = tag;
    ((u8 *)&h.f2)[0] = packet[0];
    ((u8 *)&h.f2)[1] = packet[1];
    ((u8 *)&h.f0)[0] = packet[0];
    ((u8 *)&h.f0)[1] = packet[1];
    h.f2 &= 0xF800;
    duplicate = 0;
    h.f0 &= 0x7FF;
    if (h.f2 & 0x6000) {
        h.f4 = 4;
    } else {
        h.f4 = 2;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &h.fC;
    l.v[l.count].n = 4;
    l.total += 4;
    l.count++;
    if (l.count < 8) {
        l.v[l.count].p = packet;
        l.v[l.count].n = h.f4 + h.f0;
        l.total += h.f4 + h.f0;
        l.count++;
    }
    result = net_connection_check_duplicate(connection, packet, &duplicate);
    ((u8 *)&h.f6)[0] = packet[0];
    ((u8 *)&h.f6)[1] = packet[1];
    h.f6 &= 0xF800;
    if (duplicate == 0) {
        if (h.f6 & 0x4000) {
            entry = NULL;
            sequence = net_packet_get_sequence(packet);
            if (connection + 0x24 != NULL) {
                entry = *(Type2 **)(connection + 0x30);
            }
            for (; entry != NULL; entry = entry->f4) {
                if (entry->f0 == 0) {
                    continue;
                }
                e = entry ? entry->f8 : NULL;
                ((u8 *)&h.f8)[0] = e[0];
                ((u8 *)&h.f8)[1] = e[1];
                h.f8 &= 0xF800;
                d = net_packet_get_sequence(e) - sequence;
                if (!(h.f8 & 0x4000)) {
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
            result = func_01EC1DB8(transport, (s32)connection, (s32)packet);
        } else {
            if ((u32)(*(s32 *)(connection + 0x24) - *(s32 *)(connection + 0x28)) < 0x5AB) {
                goto out;
            }
            if (h.f6 & 0x2000) {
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
    } else if (h.f6 & 0x4000) {
        result = func_01EC1DB8(transport, (s32)connection, (s32)packet);
    }
out:
    return result;
}
