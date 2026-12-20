/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00151908 and func_00151A30.
 * The caller only matches when its first callee is compiled in the same file. */
#include "common.h"

typedef struct {
    u32 readIndex;
    u32 writeIndex;
    u32 capacity;
    u32 used;
    u8 *data;
    u8 *scratch;
} DmeRing;

extern s32 func_01EA6D50(DmeRing *);
extern s32 func_01EA6EC0(DmeRing *, u8 *, u32);
extern s32 func_01EA71C8(DmeRing *, u32 *);
extern s32 func_01EA71F0(DmeRing *, u32 *);
extern void *func_0011A370(void *, const void *, u32);

/* Copies length bytes out of the ring without consuming them. */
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
    status = func_01EA71C8(ring, &available);
    if (status) {
        return status;
    }
    if (length <= available) {
        status = func_01EA71F0(ring, &contiguous);
        if (status) {
            return status;
        }
        if (length <= contiguous) {
            func_0011A370(dst, ring->data + ring->readIndex, length);
        } else {
            func_0011A370(dst, ring->data + ring->readIndex, contiguous);
            func_0011A370(dst + contiguous, ring->data, length - contiguous);
        }
        return 0;
    }
    return 200;
}

s32 func_01EA70F8__pal(DmeRing *ring, s32 compact, u8 *scratch) {
    u32 available = 0;
    s32 status;

    if (!ring) {
        return 2;
    }
    if (compact && !scratch) {
        return 2;
    }
    if (ring->readIndex) {
        status = func_01EA71C8(ring, &available);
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
            status = func_01EA6D50(ring);
            if (status) {
                return status;
            }
            status = func_01EA6EC0(ring, scratch, available);
            if (status) {
                return status;
            }
        }
    }
    return 0;
}
