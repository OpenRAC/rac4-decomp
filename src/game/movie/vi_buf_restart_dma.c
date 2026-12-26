/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { u32 data; u32 tags; s32 block_count; s32 dma_start; s32 dma_count; s32 byte_count; s32 size; u32 madr; u32 tadr; u32 qwc; u32 chcr; u32 from_madr; u32 from_qwc; u32 from_chcr; u32 ipu_bp; u32 ipu_ctrl; s32 sema; s32 active; } ViBuf;

extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern void dma_ipu_to_set_chcr(s32);
extern void dma_ipu_from_set_chcr(s32);
extern s32 vi_buf_get_block_index();

/* Resume the saved DMA: back the input address up over the data the IPU had buffered but not
   decoded, then restore both channels and the IPU bit position. Returns 1. */
s32 vi_buf_restart_dma(ViBuf *vi_buf) {
    u32 saved_bp = vi_buf->ipu_bp;
    u32 bit_position = saved_bp & 0x7F;
    u32 buffered_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi_buf->madr - buffered_qwords * 16;
    u32 qwc = vi_buf->qwc + buffered_qwords;
    u32 chcr = vi_buf->chcr | 0x100;
    u32 tadr = vi_buf->tadr;
    wait_sema(vi_buf->sema);
    if (madr < vi_buf->data) {
        s32 tag;
        s32 m;
        qwc = (vi_buf->data - madr) >> 4;
        tadr = vi_buf->tags & 0xFFFFFFF;
        madr += vi_buf->block_count << 11;
        tag = 0;
        if (vi_buf->madr != vi_buf->data) {
            tag = vi_buf->madr == vi_buf->data + (vi_buf->block_count << 11) ? 0 : 3;
        }
        chcr = (vi_buf->chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi_buf->block_count - vi_buf->dma_start) % vi_buf->block_count;
        if (m < 0 || m >= vi_buf->dma_count) {
            vi_buf->dma_start = vi_buf->block_count - 1;
            vi_buf->dma_count = vi_buf->dma_count + 1;
        }
    } else {
        s32 a = vi_buf_get_block_index(vi_buf, vi_buf->madr);
        s32 b = vi_buf_get_block_index(vi_buf, madr);
        if (a != b) {
            s32 tag;
            s32 m;
            tadr = (vi_buf->tags + a * 16) & 0xFFFFFFF;
            qwc = (vi_buf->data + (a << 11) - madr) >> 4;
            tag = vi_buf->data + (vi_buf->madr - vi_buf->data) % (u32)(vi_buf->block_count << 11) == vi_buf->data + (((vi_buf->dma_start + vi_buf->dma_count) % vi_buf->block_count) << 11) ? 0 : 3;
            chcr = (vi_buf->chcr & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (b + vi_buf->block_count - vi_buf->dma_start) % vi_buf->block_count;
            if (m < 0 || m >= vi_buf->dma_count) {
                vi_buf->dma_start = b;
                vi_buf->dma_count = vi_buf->dma_count + 1;
            }
        }
    }
    if (vi_buf->from_madr != 0 && vi_buf->from_qwc != 0) {
        *(volatile u32 *)0x1000B010 = vi_buf->from_madr;
        *(volatile u32 *)0x1000B020 = vi_buf->from_qwc;
        dma_ipu_from_set_chcr(vi_buf->from_chcr | 0x100);
    }
    if (vi_buf->dma_count != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_position;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi_buf->dma_count != 0) {
        dma_ipu_to_set_chcr(chcr);
    }
    *(volatile u32 *)0x10002010 = vi_buf->ipu_ctrl;
    vi_buf->active = 1;
    signal_sema(vi_buf->sema);
    return 1;
}
