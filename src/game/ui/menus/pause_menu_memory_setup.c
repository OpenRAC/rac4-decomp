#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad0;
    s32 unk4;
    s32 unk8;
    s32 padC[4];
    s32 unk1C;
    s32 frame_save_buffer;
    s32 block_base_a;
    s32 block_base_b;
    s32 pad2C[8];
    u8 pad4C[3];
    u8 memory_ready;
    u8 reload_memory;
    u8 pad51[3];
    s32 unk54;
    s32 pad58[2];
    s32 saved_vram_base;
} PauseMenu;

typedef struct {
    s32 pad0[3];
    s32 packet_buffer_a;
    s32 packet_buffer_b;
} MemoryLayout;

extern s32 sce_gs_sync_v(s32 arg0);
extern void pause_menu_text_buffers_alloc(void);
extern void pause_menu_assign_blocks(s32 arg0);
extern void dma_buffer_reset(void);
extern void packet_wait_flags(s32 mask);
extern void gs_memory_save(s32 arg0, s32 arg1, s32 arg2);

extern PauseMenu pause_menu;
extern MemoryLayout memory_layout[];
extern s32 D_0021EDE8;
extern s32 D_0021EDEC;
extern s32 packet_buffer_size;
extern s32 D_001D3F44[];
extern s32 vram_frame_buffer_address[];
extern s32 vram_alloc_base;
extern s32 frame_counter;

/* Unless the reload flag says the memory is already set up, carves the pause menu's buffers out
   of the level memory and restarts its allocators; then clears the three status bytes. */
void pause_menu_memory_setup(void) {
    if (pause_menu.memory_ready == 0 || pause_menu.reload_memory != 0) {
        s32 k = 0x30000;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter++;
        pause_menu.saved_vram_base = vram_alloc_base;
        pause_menu.unk4 = memory_layout[0].packet_buffer_a + k;
        pause_menu.unk8 = memory_layout[0].packet_buffer_b + k;
        packet_buffer_size = k;
        pause_menu_text_buffers_alloc();
        pause_menu.unk1C = pause_menu.unk4 + 0xC000;
        pause_menu.frame_save_buffer = pause_menu.unk8 + 0xC000;
        pause_menu.block_base_a = pause_menu.unk1C + k;
        pause_menu.block_base_b = pause_menu.frame_save_buffer + 0xE0000;
        pause_menu.unk4 = pause_menu.block_base_a + 0xD6400;
        pause_menu.unk8 = pause_menu.block_base_b + 0x61C00;
        pause_menu_assign_blocks(1);
        D_0021EDE8 = 0x2000;
        D_0021EDEC = 0x1000;
        dma_buffer_reset();
        gs_memory_save(pause_menu.frame_save_buffer, vram_frame_buffer_address[0], D_001D3F44[0] << 11);
    }
    pause_menu.memory_ready = 0;
    pause_menu.reload_memory = 0;
    pause_menu.unk54 = 0;
}
