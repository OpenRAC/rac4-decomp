/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"

/* Stores the ring's free byte count in out. Returns 0, or 2 for a null argument. */
s32 dme_ring_free(NetTransferQueue *ring, s32 *out) {
    if (ring == NULL) {
        return 2;
    }
    if (out == NULL) {
        return 2;
    }
    *out = ring->f8 - ring->used;
    return 0;
}
