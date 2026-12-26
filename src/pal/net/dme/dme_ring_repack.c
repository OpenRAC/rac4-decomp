/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00151908 and func_00151A30.
 * The caller only matches when its first callee is compiled in the same file. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u32 readIndex;
    u32 writeIndex;
    u32 capacity;
    u32 used;
    u8 *data;
    u8 *scratch;
} DmeRing;

extern s32 dme_ring_reset(DmeRing *);
extern s32 dme_ring_append(DmeRing *, u8 *, u32);
extern s32 dme_ring_used_bytes(DmeRing *, u32 *);
extern s32 dme_ring_read_span(DmeRing *, u32 *);
extern void *libc_memcpy(void *, const void *, u32);

/* Copies arg2 bytes from the ring into arg0 without consuming them, in two parts when they wrap.
   Returns 0, 2 for bad input or 0xC8 when fewer bytes are stored. */
s32 func_01EA6FD0__pal(u8 *dst, DmeRing *ring, u32 length) {
    u32 available = 0;
    u32 contiguous = 0;
    s32 status;

    if (!dst) {
        return 2;
    }
    if (!ring) {
        return 2;
    }
    if (!length) {
        return 2;
    }
    status = dme_ring_used_bytes(ring, &available);
    if (status) {
        return status;
    }
    if (length <= available) {
        status = dme_ring_read_span(ring, &contiguous);
        if (status) {
            return status;
        }
        if (length <= contiguous) {
            libc_memcpy(dst, ring->data + ring->readIndex, length);
        } else {
            libc_memcpy(dst, ring->data + ring->readIndex, contiguous);
            libc_memcpy(dst + contiguous, ring->data, length - contiguous);
        }
        return 0;
    }
    return 200;
}

/* Resets the cursors of an empty ring; when compact is 1, moves the unread bytes to the start
   through scratch. Returns 0, 2 for bad input or the failing step's error. */
s32 dme_ring_repack(DmeRing *ring, s32 compact, u8 *scratch) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (compact && !scratch) {
        return 2;
    }
    if (ring->readIndex) {
        status = dme_ring_used_bytes(ring, &available);
        if (status) {
            return status;
        }
        if (!available) {
            ring->readIndex = 0;
            ring->writeIndex = 0;
        } else if (compact == 1) {
            status = func_01EA6FD0__pal(scratch, ring, available);
            if (status) {
                return status;
            }
            status = dme_ring_reset(ring);
            if (status) {
                return status;
            }
            status = dme_ring_append(ring, scratch, available);
            if (status) {
                return status;
            }
        }
    }
    return 0;
}
