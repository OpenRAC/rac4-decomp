/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern int create_sema();
extern s32 net_ring_alloc(s32 a0, s32 a1);
extern s32 net_ring_free(void *p);
extern s32 net_ring_alloc_aligned(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} SemaphoreParams;

typedef struct {
    s32 semaphore;
    char pad4[0x18];
    s32 f1C;
    s32 write_position;
    s32 capacity;
    u32 buffer_base;
    u32 buffer_limit;
    s32 *cursors;
    char pad34[0x10];
    void *f44;
    void *storage;
} NetTransferRing;

/* Allocates a 0x4C-byte ring record with 64-byte-aligned storage of the configured size, resets
   the shared cursors through uncached addresses, creates its semaphore and returns the record in
   out. Returns -1 on allocation failure. */
s32 net_ring_create(s32 *config, NetTransferRing **out)
{
    NetTransferRing *ring = 0;
    SemaphoreParams sema_params;
    u32 w;
    s32 size;
    s32 m;

    if (net_ring_alloc((s32)&ring, 0x4C) != 0) {
        return -1;
    }
    libc_memset(ring, 0, 0x4C);
    if (net_ring_alloc_aligned((s32)ring + 0x44, *config, 0x40) != 0) {
        net_ring_free(&ring);
        return -1;
    }
    libc_memset(ring->storage, 0, *config);
    m = *config;
    w = config[1] | 0x20000000;
    ring->capacity = m;
    size = *config;
    ring->buffer_base = (u32)ring->storage | 0x20000000;
    ring->buffer_limit = ((u32)ring->storage | 0x20000000) + size;
    ring->cursors = (s32 *)w;
    ring->cursors[0] = 0;
    ring->cursors[4] = 0;
    ring->f1C = ring->buffer_base;
    ring->write_position = ring->buffer_base;
    libc_memset(&sema_params, 0, 0x18);
    sema_params.f8 = 1;
    sema_params.f4 = 1;
    ring->semaphore = create_sema(&sema_params);
    *out = ring;
    return 0;
}
