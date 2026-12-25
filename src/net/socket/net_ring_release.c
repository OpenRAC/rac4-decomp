/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern s32 func_00126F60(void *, s32);

typedef struct {
    void *f0;
    u32 f4;
    s32 f8;
    s32 fC;
} Type2;

/* Releases one record; when the last outstanding one is released, sends the read position to the
   other processor by DMA. The two span arguments are unused. Returns 0. */
s32 net_ring_release(u8 *ring, u8 *first, u8 *second) {
    Type2 transfer;
    s32 sz;
    if (--*(s32 *)(ring + 4) == 0) {
        sz = 0x10;
        *(s32 *)*(u32 **)(ring + 0x30) = *(s32 *)(ring + 0x1C) - *(s32 *)(ring + 0x28);
        libc_memset(&transfer, 0, 0x10);
        transfer.f0 = *(void **)(ring + 0x30);
        transfer.f8 = sz;
        transfer.f4 = *(u32 *)(ring + 0x40);
        func_00126F60(&transfer, 1);
    }
    return 0;
}
