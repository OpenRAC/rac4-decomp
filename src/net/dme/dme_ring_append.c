/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_ring_free(void *arg0, s32 *arg1);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u8 *f10;
} Type1;

/* Appends length bytes from source into the ring buffer at ring, splitting the copy on wrap. */
s32 dme_ring_append(Type1 *ring, u8 *source, u32 length) {
    s32 result;
    u32 free_bytes;

    result = 2;
    free_bytes = 0;
    if (ring != 0 && source != 0 && length != 0) {
        result = dme_ring_free(ring, (s32 *)&free_bytes);
        if (result == 0) {
            if (free_bytes >= length) {
                u32 tail = ring->f8 - ring->f4;
                if (tail >= length) {
                    libc_memcpy(ring->f10 + ring->f4, source, length);
                    ring->fC += length;
                    ring->f4 += length;
                    if (ring->f4 == ring->f8) {
                        ring->f4 = 0;
                    }
                } else {
                    libc_memcpy(ring->f10 + ring->f4, source, tail);
                    ring->fC += tail;
                    length -= tail;
                    libc_memcpy(ring->f10, source + tail, length);
                    ring->fC += length;
                    ring->f4 = length;
                }
                return 0;
            }
            return 0xC8;
        }
    }
    return result;
}
