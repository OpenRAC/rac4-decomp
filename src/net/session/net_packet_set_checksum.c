/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b0; u8 b1; } HalfwordBytes;
typedef struct { u32 size; u32 f4; u8 data[0x12]; } Pkt;
typedef struct { u16 len; u16 flags; u16 hl; } HInfo;
extern void *memcpy(void *, const void *, unsigned int);
/* Stores the word checksum, probably a checksum, behind the packet's data when there is room. */
s32 net_packet_set_checksum(Pkt *packet, u32 checksum) {
    struct { HInfo h; u32 w; } s;
    HalfwordBytes *hp = (HalfwordBytes *)((packet ? packet->data : 0) + 0x10);
    s.w = checksum;
    ((HalfwordBytes *)&s.h.len)->b0 = hp->b0; ((HalfwordBytes *)&s.h.len)->b1 = hp->b1;
    s.h.len &= 0x7FF;
    ((HalfwordBytes *)&s.h.flags)->b0 = hp->b0; ((HalfwordBytes *)&s.h.flags)->b1 = hp->b1;
    s.h.flags &= 0xF800;
    if (s.h.flags & 0x6000) {
        s.h.hl = 4;
    } else {
        s.h.hl = 2;
    }
    if (packet != 0 && s.h.hl + s.h.len < packet->size) {
        memcpy((u8 *)packet + packet->size + 4, &s.w, 4);
    }
    return 0;
}
