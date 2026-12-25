/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A368 (NTSC-U func_0013A368, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libipu: restore the IPU and its DMA channels from a saved state; 2.9-ee-991111 */
typedef struct {
    u32 f0;     /* 0x00 */
    u32 f4;     /* 0x04 */
    u32 f8;      /* 0x08 */
    u32 fC;     /* 0x0C */
    u32 f10;     /* 0x10 */
    u32 f14;      /* 0x14 */
    u32 f18;     /* 0x18 */
    u32 f1C;      /* 0x1C */
} Type1;

extern void set_ipu_from_dma_chcr(u32);
extern void set_ipu_to_dma_chcr(u32);

/* Restarts the IPU and its DMA channels from a state saved by sce_ipu_stop_dma, rewinding the
   input by the quadwords still buffered in the IPU. */
void sce_ipu_restart_dma(u8 *state) {
    Type1 *saved = (Type1 *)state;
    u32 bit_position = saved->f1C;
    u32 bit_offset = bit_position & 0x7F;
    u32 buffered = ((bit_position >> 16) & 3) + ((bit_position >> 8) & 0xF);
    u32 in_address = saved->f0 - buffered * 16;
    u32 in_quadwords = saved->f8 + buffered;

    if (saved->f10 != 0 && saved->f14 != 0) {
        *(volatile u32 *)0x1000B010 = saved->f10;
        *(volatile u32 *)0x1000B020 = saved->f14;
        set_ipu_from_dma_chcr(saved->f18 | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = bit_offset;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    if (in_address != 0 && in_quadwords != 0) {
        *(volatile u32 *)0x1000B410 = in_address;
        *(volatile u32 *)0x1000B430 = saved->f4;
        *(volatile u32 *)0x1000B420 = in_quadwords;
        set_ipu_to_dma_chcr(saved->fC | 0x100);
    }
}
