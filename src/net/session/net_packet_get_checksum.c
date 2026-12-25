/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b0; u8 b1; } U2;
typedef struct { u32 f0; u32 f4; u8 data[0x12]; } Pkt;
typedef struct { u16 len; u16 flags; u16 hl; } HInfo;
extern void *memcpy(void *, const void *, unsigned int);
/* Copies the 4-byte word stored behind the packet's data, probably its checksum, to out; writes
   0 when there is none. */
s32 net_packet_get_checksum(Pkt *packet, void *out_checksum) {
    HInfo header;
    U2 *hp = (U2 *)((packet ? packet->data : 0) + 0x10);
    ((U2 *)&header.len)->b0 = hp->b0; ((U2 *)&header.len)->b1 = hp->b1;
    header.len &= 0x7FF;
    ((U2 *)&header.flags)->b0 = hp->b0; ((U2 *)&header.flags)->b1 = hp->b1;
    header.flags &= 0xF800;
    if (header.flags & 0x6000) {
        header.hl = 4;
    } else {
        header.hl = 2;
    }
    if (packet != 0 && header.hl + header.len < packet->f0) {
        memcpy(out_checksum, (u8 *)packet + packet->f0 + 4, 4);
        return 0;
    }
    *(u32 *)out_checksum = 0;
    return 0;
}
