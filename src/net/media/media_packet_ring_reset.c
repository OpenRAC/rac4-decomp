/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, size; char _p8[0xF8]; } Ent;
typedef struct { s32 state; u32 packet_type; s32 read_sequence, count; Ent e[64]; } Obj;
/* Empties a 64-slot packet ring and puts it back in the buffering state. */
void media_packet_ring_reset(Obj *ring) {
    u32 i;
    ring->state = 1;
    ring->packet_type = 0xFFFFFF;
    ring->read_sequence = 0;
    ring->count = 0;
    for (i = 0; i < 64; i++) {
        ring->e[i].f0 = 0;
        ring->e[i].size = 0;
    }
}
