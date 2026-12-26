/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 f0; u32 f4; u8 data[0x12]; } Pkt;
typedef struct { char _p0[0x40]; u16 total; } Obj;
extern s32 net_queue_extend_packet(s32, Pkt **, Obj *, s32);
extern s32 net_packet_set_checksum(Pkt *, u32);
/* Grows a queued packet with the spans and updates the length and flags in its header. */
s32 net_queue_append_message(s32 unused, s32 queue, u16 flags, Pkt *packet, Obj *spans) {
    Pkt *t = packet;
    u16 *hp = (u16 *)((packet ? packet->data : 0) + 0x10);
    u16 old_length = *hp & 0x7FF;
    s32 result = net_queue_extend_packet(queue, &t, spans, packet ? packet->f0 - 4 : -4);
    if (result != 0) {
        return result;
    }
    { Pkt *q = t; hp = (u16 *)((q ? q->data : 0) + 0x10);
    *hp = (*hp & 0xF800) | ((old_length + spans->total) & 0x7FF) | (flags & 0xF800);
    net_packet_set_checksum(q, 0); }
    return 0;
}
