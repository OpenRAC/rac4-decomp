/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 read_offset, write_offset, capacity, used_bytes; } Ring;
/* Stores how many bytes can be written before the ring wraps, 0 when it is full. Returns 0, or 2
   for a null argument. */
s32 dme_ring_write_span(Ring *ring, u32 *span) {
    if (ring == 0) {
        return 2;
    }
    if (span == 0) {
        return 2;
    }
    if (ring->used_bytes == ring->capacity) {
        *span = 0;
    } else if (ring->write_offset >= ring->read_offset) {
        *span = ring->capacity - ring->write_offset;
    } else {
        *span = ring->read_offset - ring->write_offset;
    }
    return 0;
}
