/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1AB0 (NTSC-U func_003B1910, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 dma_ipu_to_set_chcr();
extern void dma_set_source_tag();
typedef struct { s32 data; s32 tags; s32 block_count; s32 dma_start; s32 dma_count; s32 byte_count; u8 p18[0x2C]; s32 active; u8 p48[8]; s32 time_stamps; s32 time_stamp_max; s32 time_stamp_count; s32 time_stamp_write; } ViBuf;
/* Empties the video input ring and its time stamp queue, rebuilds the circular DMA tag list and
   restarts the channel to the IPU. Returns 1. */
s32 vi_buf_reset(ViBuf *vi_buf) {
    s32 i = 0;
    vi_buf->active = 1;
    vi_buf->dma_start = 0;
    vi_buf->dma_count = 0;
    vi_buf->byte_count = 0;
    vi_buf->time_stamp_count = 0;
    vi_buf->time_stamp_write = 0;
    if (vi_buf->time_stamp_max > 0) {
        long m = -1;
        s32 offset = 0;
        do {
            i++;
            *(long *)(offset + vi_buf->time_stamps) = m;
            *(long *)(offset + vi_buf->time_stamps + 8) = m;
            *(s32 *)(offset + vi_buf->time_stamps + 0x10) = 0;
            *(s32 *)(offset + vi_buf->time_stamps + 0x14) = 0;
            offset += 0x18;
        } while (i < vi_buf->time_stamp_max);
    }
    i = 0;
    while (i < vi_buf->block_count) {
        dma_set_source_tag((unsigned long *)(vi_buf->tags + i * 16), (vi_buf->data + i * 0x800) & 0xFFFFFFF, 3, 0x80);
        i++;
    }
    dma_set_source_tag((unsigned long *)(vi_buf->tags + i * 16), vi_buf->tags & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = vi_buf->data & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = vi_buf->tags & 0xFFFFFFF;
    dma_ipu_to_set_chcr(5);
    return 1;
}
