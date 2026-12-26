/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "net_transfer_record.h"
#include "names/net.h"

/* Points out at the next writable byte of the ring. Returns 0, 2 for a null argument or 0xC8
   when the ring is full. */
s32 dme_ring_write_pointer(NetTransferQueue *ring, s32 *out) {
    s32 free_bytes = 0;
    s32 status;

    if (ring == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    status = dme_ring_free(ring, &free_bytes);
    if (status != 0) {
        return status;
    }
    if (free_bytes != 0) {
        *out = ring->f10 + ring->write_index;
    } else {
        return 0xC8;
    }
    return 0;
}
