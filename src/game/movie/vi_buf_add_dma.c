/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 block_data; s32 tags; s32 block_count; s32 read_block; s32 queued_blocks; s32 pending_bytes; u8 p18[0x28]; s32 sema; s32 is_active; } ViBuf;

extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern void dma_ipu_to_set_chcr(s32);
extern s32 vi_buf_get_block_index();
extern void dma_set_source_tag();
extern void movie_report_error();
extern u8 str_dma_add_not_active[];

/* Retire the blocks the IPU input DMA has finished with, add DMA tags for newly filled
   2048-byte blocks and restart the transfer. Returns 0 if the ring is not active. */
s32 vi_buf_add_dma(ViBuf *ring)
{
    s32 patched_last = 0;
    u32 chcr;
    s32 dma_block;
    s32 done_blocks;
    s32 new_blocks;
    s32 first_new;
    s32 i;

    wait_sema(ring->sema);
    if (ring->is_active == 0) {
        movie_report_error(str_dma_add_not_active);
        return 0;
    }
    dma_ipu_to_set_chcr(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_block = vi_buf_get_block_index(ring, *(volatile u32 *)0x1000B410);
    done_blocks = (dma_block + ring->block_count - ring->read_block) % ring->block_count;
    new_blocks = ring->pending_bytes / 0x800;
    ring->pending_bytes = ring->pending_bytes - new_blocks * 0x800;
    ring->read_block = (ring->read_block + done_blocks) % ring->block_count;
    ring->queued_blocks = ring->queued_blocks - done_blocks;
    first_new = (ring->read_block + ring->queued_blocks) % ring->block_count;
    if (new_blocks > 0) {
        s32 last_offset = ring->block_count - 1;
        s32 last_block = (ring->read_block + ring->queued_blocks + last_offset) % ring->block_count;
        dma_set_source_tag(ring->tags + last_block * 16, ring->block_data + last_block * 0x800, 3, 0x80);
        patched_last = 1;
    }
    {
        s32 block = first_new;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
            dma_set_source_tag(ring->tags + block * 16, ring->block_data + block * 0x800, tag_id, 0x80);
            block = (block + 1) % ring->block_count;
        }
    }
    ring->queued_blocks = ring->queued_blocks + new_blocks;
    if (ring->queued_blocks != 0) {
        if (patched_last) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        dma_ipu_to_set_chcr(chcr | 0x100);
    }
    signal_sema(ring->sema);
    return 1;
}
