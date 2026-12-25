/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; char _p8[0xF8]; } Ent;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; Ent e[64]; } Blk;
extern s32 dme_heap_calloc(Blk **, s32);
/* Allocates an empty 64-slot packet ring. Returns NULL when allocation fails. */
Blk *media_packet_ring_create(void) {
    Blk *ring = 0;
    dme_heap_calloc(&ring, sizeof(Blk));
    if (ring != 0) {
        u32 i;
        ring->f4 = 0xFFFFFF;
        ring->f0 = 1;
        ring->f8 = 0;
        ring->fC = 0;
        for (i = 0; i < 64; i++) {
            ring->e[i].f0 = 0;
            ring->e[i].f4 = 0;
        }
    }
    return ring;
}
