/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 payload_length; u16 length_flags; u16 header_size; } Type1;
typedef struct { s32 f0; s32 f4; } Type3;
typedef struct { Type3 f0; s32 f8; } Type4;
extern void *net_queue_insert_after(void *, s32, void *);
extern void *net_queue_last(void *arg0);

/* Appends the packet and, behind it, a 12-byte record of the sender's address and port to the
   connection's queue at +0x2C. */
void *net_endpoint_queue_datagram(u8 *connection, u8 *packet, Type3 arg2, s32 arg3) {
    Type4 t;
    IovList l;
    Type1 h;

    t.f0 = arg2;
    t.f8 = arg3;
    ((u8 *)&h.length_flags)[0] = packet[0];
    ((u8 *)&h.length_flags)[1] = packet[1];
    ((u8 *)&h.payload_length)[0] = packet[0];
    ((u8 *)&h.payload_length)[1] = packet[1];
    h.length_flags &= 0xF800;
    h.payload_length &= 0x7FF;
    if (h.length_flags & 0x6000) {
        h.header_size = 4;
    } else {
        h.header_size = 2;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = packet;
    l.v[l.count].n = h.header_size + h.payload_length;
    l.total += h.header_size + h.payload_length;
    l.count++;
    if (l.count < 8) {
        l.v[l.count].p = &t;
        l.v[l.count].n = 0xC;
        l.total += 0xC;
        l.count++;
    }
    return net_queue_insert_after(connection + 0x2C, (s32)net_queue_last(connection + 0x2C), &l);
}
