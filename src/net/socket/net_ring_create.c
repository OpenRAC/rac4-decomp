/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern int func_00126BA0();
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
} Type1;

typedef struct {
    s32 f0;
    char pad4[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u32 f28;
    u32 f2C;
    s32 *f30;
    char pad34[0x10];
    void *f44;
    void *f48;
} Type2;

/* Allocates a 0x4C-byte ring record with 64-byte-aligned storage of the configured size, resets
   the shared cursors through uncached addresses, creates its semaphore and returns the record in
   out. Returns -1 on allocation failure. */
s32 net_ring_create(s32 *config, Type2 **out)
{
    Type2 *ring = 0;
    Type1 sema_params;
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
    libc_memset(ring->f48, 0, *config);
    m = *config;
    w = config[1] | 0x20000000;
    ring->f24 = m;
    size = *config;
    ring->f28 = (u32)ring->f48 | 0x20000000;
    ring->f2C = ((u32)ring->f48 | 0x20000000) + size;
    ring->f30 = (s32 *)w;
    ring->f30[0] = 0;
    ring->f30[4] = 0;
    ring->f1C = ring->f28;
    ring->f20 = ring->f28;
    libc_memset(&sema_params, 0, 0x18);
    sema_params.f8 = 1;
    sema_params.f4 = 1;
    ring->f0 = func_00126BA0(&sema_params);
    *out = ring;
    return 0;
}
