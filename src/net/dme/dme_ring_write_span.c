/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 f0, f4, f8, fC; } Ring;
/* Stores how many bytes can be written before the ring wraps, 0 when it is full. Returns 0, or 2
   for a null argument. */
s32 dme_ring_write_span(Ring *ring, u32 *span) {
    if (ring == 0) {
        return 2;
    }
    if (span == 0) {
        return 2;
    }
    if (ring->fC == ring->f8) {
        *span = 0;
    } else if (ring->f4 >= ring->f0) {
        *span = ring->f8 - ring->f4;
    } else {
        *span = ring->f0 - ring->f4;
    }
    return 0;
}
