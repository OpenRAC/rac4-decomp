/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 priority_upper;
    u16 priority_lower;
    u16 skip_lower;
    u16 skip_upper;
    void *ring_address;
    u32 ring_mask;
} DmaEnvParams;
extern u8 dma_stall_source_codes[];
extern u8 dma_stall_drain_codes[];
extern u8 dma_memory_fifo_codes[];
extern DmaEnvParams dma_current_env;

/* Checks the DMA settings and writes them to the controller, then keeps a copy; a negative number tells which one is out of range. */
s32 dma_put_env(DmaEnvParams *env)
{
    u32 ctrl;
    u32 priority;
    u32 skip;
    u32 ring;
    u32 mask;

    ctrl = *(volatile u32 *)0x1000E000;
    priority = *(volatile u32 *)0x1000E020;
    skip = *(volatile u32 *)0x1000E030;
    ring = *(volatile u32 *)0x1000E050;
    mask = *(volatile u32 *)0x1000E040;
    if (env->f0 >= 10) {
        return -1;
    }
    if (env->f1 >= 10) {
        return -2;
    }
    if (env->f2 >= 10) {
        return -3;
    }
    if (env->f3 >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (dma_stall_source_codes[env->f0] << 4);
    ctrl = (ctrl & ~0xC0) | (dma_stall_drain_codes[env->f1] << 6);
    ctrl = (ctrl & ~0xC) | (dma_memory_fifo_codes[env->f2] << 2);
    if (env->f3 != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->f3 - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    priority = (env->priority_upper << 16) | env->priority_lower;
    skip = (env->skip_upper << 16) | env->skip_lower;
    ring = (u32)env->ring_address;
    mask = env->ring_mask;
    *(volatile u32 *)0x1000E000 = ctrl;
    *(volatile u32 *)0x1000E020 = priority;
    *(volatile u32 *)0x1000E030 = skip;
    *(volatile u32 *)0x1000E050 = ring;
    *(volatile u32 *)0x1000E040 = mask;
    dma_current_env = *env;
    return 0;
}
