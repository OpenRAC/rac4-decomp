/* cflags: -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; u8 p18[0x28]; s32 f40; s32 f44; } Type1;

extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern void func_004F0C58(s32);
extern s32 func_004F0BA0();
extern void dma_set_source_tag();
extern void func_004EF6A0();
extern u8 D_003D3218[];

/* Retire the blocks the IPU input DMA has finished with, add DMA tags for newly filled
   2048-byte blocks and restart the transfer. Returns 0 if the ring is not active. */
s32 func_004F1010(Type1 *ring)
{
    s32 patched_last = 0;
    u32 chcr;
    s32 dma_block;
    s32 done_blocks;
    s32 new_blocks;
    s32 first_new;
    s32 i;

    func_00126BE0(ring->f40);
    if (ring->f44 == 0) {
        func_004EF6A0(D_003D3218);
        return 0;
    }
    func_004F0C58(5);
    chcr = *(volatile u32 *)0x1000B400;
    dma_block = func_004F0BA0(ring, *(volatile u32 *)0x1000B410);
    done_blocks = (dma_block + ring->f8 - ring->fC) % ring->f8;
    new_blocks = ring->f14 / 0x800;
    ring->f14 = ring->f14 - new_blocks * 0x800;
    ring->fC = (ring->fC + done_blocks) % ring->f8;
    ring->f10 = ring->f10 - done_blocks;
    first_new = (ring->fC + ring->f10) % ring->f8;
    if (new_blocks > 0) {
        s32 last_offset = ring->f8 - 1;
        s32 last_block = (ring->fC + ring->f10 + last_offset) % ring->f8;
        dma_set_source_tag(ring->f4 + last_block * 16, ring->f0 + last_block * 0x800, 3, 0x80);
        patched_last = 1;
    }
    {
        s32 block = first_new;
        for (i = 0; i < new_blocks; i++) {
            s32 tag_id = i != new_blocks - 1 ? 3 : 0;
            dma_set_source_tag(ring->f4 + block * 16, ring->f0 + block * 0x800, tag_id, 0x80);
            block = (block + 1) % ring->f8;
        }
    }
    ring->f10 = ring->f10 + new_blocks;
    if (ring->f10 != 0) {
        if (patched_last) {
            chcr = (chcr & 0xFFFFFFF) | 0x30000000;
        }
        func_004F0C58(chcr | 0x100);
    }
    func_00126BC0(ring->f40);
    return 1;
}
