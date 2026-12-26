#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_vram_start_address[];
extern s32 vram_alloc_base;
extern u8 class_slot_by_id[];
extern u8 moby_class_slot_ids[];
extern u8 D_0024CD70[];
extern u8 D_0024C5F0[];
extern u8 tie_class_texture_indices[];
extern u8 D_00331700[];
extern u8 shrub_class_texture_indices[];
extern u8 D_0032A2E0[];
extern s32 D_0026B7E0[];
extern void disc_read_reset(void);
extern void packet_buffer_set_level_size(void);
extern void memory_layout_init_level(void);
extern void fill_words(u8 *, s32, s32);
extern void screen_info_setup(void);
extern void view_setup_projection(void);
extern void depth_probes_clear(void);
extern void dma_buffer_reset(void);
extern void particle_types_init(void);
extern void gfx_install_dma_handlers(void);
extern void moby_groups_reset(void);
extern void moby_class_pools_reset(void);
s32 D_gp_v = 0;

/* Resets per-level rendering and system state: clears the class and instance tables,
   reinitializes the display lists and DMA handlers and zeroes 128 words. */
void level_systems_reset(void) {
    s32 i;
    s32 v;

    disc_read_reset();
    packet_buffer_set_level_size();
    memory_layout_init_level();
    v = level_vram_start_address[0];
    D_gp_v = v;
    vram_alloc_base = v;
    fill_words(class_slot_by_id, -1, 0x2800);
    fill_words(moby_class_slot_ids, -1, 0x1E0);
    fill_words(D_0024CD70, -1, 0xF00);
    fill_words(D_0024C5F0, 0, 0xF0);
    fill_words(tie_class_texture_indices, -1, 0x800);
    fill_words(D_00331700, 0, 0x80);
    fill_words(shrub_class_texture_indices, -1, 0x400);
    fill_words(D_0032A2E0, 0, 0x40);
    screen_info_setup();
    view_setup_projection();
    depth_probes_clear();
    dma_buffer_reset();
    particle_types_init();
    gfx_install_dma_handlers();
    moby_groups_reset();
    moby_class_pools_reset();
    for (i = 0x7F; i >= 0; i--) {
        D_0026B7E0[i] = 0;
    }
}
