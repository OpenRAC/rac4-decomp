/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 size; char _p8[0xF8]; } Ent;
typedef struct { s32 state; s32 packet_type; s32 read_sequence; s32 count; Ent e[64]; } Blk;
extern s32 dme_heap_calloc(Blk **, s32);
/* Allocates an empty 64-slot packet ring. Returns NULL when allocation fails. */
Blk *media_packet_ring_create(void) {
    Blk *ring = 0;
    dme_heap_calloc(&ring, sizeof(Blk));
    if (ring != 0) {
        u32 i;
        ring->packet_type = 0xFFFFFF;
        ring->state = 1;
        ring->read_sequence = 0;
        ring->count = 0;
        for (i = 0; i < 64; i++) {
            ring->e[i].f0 = 0;
            ring->e[i].size = 0;
        }
    }
    return ring;
}
