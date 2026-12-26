/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_ring_free(void *arg0, s32 *arg1);

typedef struct {
    u32 f0;
    u32 write_offset;
    u32 capacity;
    u32 used_bytes;
    u8 *data;
} DmeRing;

/* Appends length bytes from source into the ring buffer at ring, splitting the copy on wrap. */
s32 dme_ring_append(DmeRing *ring, u8 *source, u32 length) {
    s32 result;
    u32 free_bytes;

    result = 2;
    free_bytes = 0;
    if (ring != 0 && source != 0 && length != 0) {
        result = dme_ring_free(ring, (s32 *)&free_bytes);
        if (result == 0) {
            if (free_bytes >= length) {
                u32 tail = ring->capacity - ring->write_offset;
                if (tail >= length) {
                    libc_memcpy(ring->data + ring->write_offset, source, length);
                    ring->used_bytes += length;
                    ring->write_offset += length;
                    if (ring->write_offset == ring->capacity) {
                        ring->write_offset = 0;
                    }
                } else {
                    libc_memcpy(ring->data + ring->write_offset, source, tail);
                    ring->used_bytes += tail;
                    length -= tail;
                    libc_memcpy(ring->data, source + tail, length);
                    ring->used_bytes += length;
                    ring->write_offset = length;
                }
                return 0;
            }
            return 0xC8;
        }
    }
    return result;
}
