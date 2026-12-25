/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, f4; char _p8[0xF8]; } Ent;
typedef struct { s32 f0; u32 f4; s32 f8, fC; Ent e[64]; } Obj;
/* Empties a 64-slot packet ring and puts it back in the buffering state. */
void media_packet_ring_reset(Obj *ring) {
    u32 i;
    ring->f0 = 1;
    ring->f4 = 0xFFFFFF;
    ring->f8 = 0;
    ring->fC = 0;
    for (i = 0; i < 64; i++) {
        ring->e[i].f0 = 0;
        ring->e[i].f4 = 0;
    }
}
