/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

/* Copies the pending records of a 64-slot ring into dst from its read index, advancing the index, and returns the bytes copied. */
extern void libc_memcpy(u8 *, u8 *, s32);

s32 media_packet_ring_read(u8 *ring, void **out_kind, u8 *dst, u32 capacity) {
    s32 total;
    s32 start;
    s32 idx;
    u32 size;
    u8 *rec;

    total = 0;
    if (ring == NULL) {
        return total;
    }
    idx = *(s32 *)(ring + 8) & 0x3F;
    start = idx;
    *out_kind = *(void **)(ring + 4);
    if (*(s32 *)ring == 1) {
        return total;
    }
    while (capacity != 0
           && (rec = ring + (idx << 8) + 0x10, size = *(u32 *)(rec + 4), capacity >= size)) {
        if (size != 0) {
            libc_memcpy(dst + total, rec + 8, size);
            total += size;
            *(s32 *)(rec + 4) = 0;
            capacity -= size;
            *(s32 *)(ring + 0xC) -= 1;
            *(s32 *)(ring + 8) = *(s32 *)rec + 1;
        } else if (*(s32 *)ring != 2) {
            return total;
        }
        idx = (idx + 1) & 0x3F;
        if (idx == start) {
            break;
        }
    }
    if (*(s32 *)ring == 2) {
        if (!(*(u32 *)(ring + 0xC) >= 0x30)) {
            *(s32 *)ring = 0;
        }
    }
    return total;
}
