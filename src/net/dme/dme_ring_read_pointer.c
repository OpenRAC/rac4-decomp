/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct { s32 read_offset, f4, f8, fC, data; } DmeRing;

extern s32 dme_ring_used_bytes(void *object, s32 *out);

/* Points out at the first readable byte of the ring. Returns 0, 2 for a null argument or 0xC8
   when the ring is empty. */
s32 dme_ring_read_pointer(DmeRing *ring, s32 *out) {
    s32 used = 0;
    s32 status;

    if (ring == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    status = dme_ring_used_bytes(ring, &used);
    if (status != 0) {
        return status;
    }
    if (used != 0) {
        *out = ring->data + ring->read_offset;
    } else {
        return 0xC8;
    }
    return 0;
}
