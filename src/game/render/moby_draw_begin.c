/* cflags: -O2 -G8 -Wa,-G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u16 moby_vu1_program_size[];
extern u8 moby_vu1_program[];
extern u8 moby_draw_setup_chain[];
extern u8 D_00221270[2];
extern u8 moby_palette_upload_list[];
extern s32 loaded_vu1_program;
extern s32 display_list_cursor;
extern s32 moby_texture_upload_tag[2];
extern s32 packet_buffers[];
extern s32 packet_buffer_index;
extern s32 D_00221E3C;
extern s32 packet_buffer_moby_end;
extern s32 vram_alloc_base;
extern s32 D_00221310;
extern s32 vram_alloc_ptr;
extern u8 *moby_palette_upload_cursor;
extern s32 moby_draw_packet_limit;
extern s32 D_00221408;
extern s32 D_00221448;
extern s32 packet_buffer_used_before_mobys;

extern void vu1_add_data_ref(u8 *, s32);
extern void vif0_send_chain_once(u8 *);
extern void gs_set_register_cached(void *, s32, u64, s32);

/* Sets up moby drawing: loads the VU1 program and GS TEST register and resets the frame's drawing pointers. */
void moby_draw_begin(void) {
    s32 dma;
    s32 used;
    s32 limit;
    s32 early;
    s32 slot;

    vu1_add_data_ref(moby_vu1_program, moby_vu1_program_size[0]);
    loaded_vu1_program = 6;
    vif0_send_chain_once(moby_draw_setup_chain);
    gs_set_register_cached(D_00221270, 0x47, 0x5360B, 0);
    dma = display_list_cursor;
    moby_texture_upload_tag[0] = dma;
    dma += 0x10;
    D_00221448 = 0;
    used = dma - packet_buffers[packet_buffer_index];
    packet_buffer_used_before_mobys = used;
    early = vram_alloc_base;
    slot = D_00221310;
    limit = D_00221E3C;
    if (limit < used) {
        limit = used;
    }
    vram_alloc_ptr = early;
    moby_palette_upload_cursor = moby_palette_upload_list;
    moby_draw_packet_limit = packet_buffer_moby_end - 0x8000;
    D_00221408 = slot;
    D_00221E3C = limit;
    display_list_cursor = dma;
}
