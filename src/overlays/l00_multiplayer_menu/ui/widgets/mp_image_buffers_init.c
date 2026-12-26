#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 D_L00_00220C28 = 0;
extern s32 D_L00_00220C2C;
s32 D_L00_00220C38 = 0;
extern s32 level_frame_count_l00;
extern s32 mp_image_buffer_address_offset;
extern u8 level_asset_pointers[];

extern void packet_wait_flags(u32 mask);
extern s32 sce_gs_sync_v(s32);
extern void dma_buffer_reset(void);

/* Opens the menu heap from the level header when the anchor is still unset. */
void mp_image_buffers_init(void) {
    u8 *base;
    u32 addend;
    u32 begin;

    if (D_L00_00220C28 == 0) {
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        base = level_asset_pointers;
        addend = 0x80000;
        level_frame_count_l00 += 1;
        begin = *(u32 *)(base + 0xC) + addend;
        D_L00_00220C2C = begin + 0x40000;
        D_L00_00220C38 = *(u32 *)(base + 0x10) + addend;
        mp_image_buffer_address_offset = addend;
        D_L00_00220C28 = begin;
        dma_buffer_reset();
    }
}
