/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"

s32 dme_ring_repack(NetTransferQueue *, s32, s32);

/* Normalizes a ring with its stored scratch buffer. When compact is set, a ring without scratch
   gives 0xC9. */
s32 dme_ring_normalize(NetTransferQueue *ring, s32 compact) {
    if (ring == NULL) {
        return 2;
    }
    if (compact != 0 && ring->scratch == 0) {
        return 0xC9;
    }
    return dme_ring_repack(ring, compact, ring->scratch);
}
