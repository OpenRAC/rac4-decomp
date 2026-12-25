#include "common.h"
#include "names/net.h"

/* Stores in span how many readable bytes lie before the ring wraps, 0 when it is empty. Returns
   0, or 2 for a null argument. */
s32 dme_ring_read_span(void *ring, s32 *span) {
    s32 result = 2;
    u32 read_index;
    u32 write_index;
    u32 diff;
    if (ring != 0) {
        if (span != 0) {
            if (*(u32 *)((char *)ring + 0xC) != 0) {
                read_index = *(u32 *)((char *)ring + 0x0);
                write_index = *(u32 *)((char *)ring + 0x4);
                diff = write_index - read_index;
                if (read_index < write_index) {
                    *span = diff;
                } else {
                    *span = *(u32 *)((char *)ring + 0x8) - read_index;
                }
            } else {
                *span = 0;
            }
            result = 0;
        }
    }
    return result;
}
