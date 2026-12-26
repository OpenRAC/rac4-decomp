#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern void flush_cache(s32);
extern void camera_build_view_matrices(void);
extern void view_load_fog_settings(s32);
extern void view_setup_projection(void);
extern s32 viewport_layout_for_view(s32);
extern void texture_uploads_frame_begin(s32);
extern void dma_close_draw_section(void);
extern void draw_callbacks_run(s32 *);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void moby_patch_gifs(void);
extern void moby_draw_all();
extern void particle_draw_all(void);
extern void tfrag_patch_gif_tags(void);
extern void tfrag_draw(void);
extern void tfrag_apply_lighting(void *);
extern void vif0_send_chain_once(u8 *);
extern void packet_wait_flags(s32 mask);
extern void gs_add_register_write(s32 reg, u64 value, s32 retained_mode);
extern void func_004E7BE8(void);
extern void gs_alpha_blend_state_add(void);
extern void dma_add_irq_tag(u32 x);
extern void sky_draw_pass(void);
extern void screen_effects_refresh_layout(void);
extern void screen_effects_draw_capture(void);
extern void screen_effects_draw_blur_overlay(void);
extern void screen_region_effect_draw(void);
extern void vu1_program_packet_append(void);
extern void vif_add_clear_write_mask(void);
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);

extern u8 D_00100AE0[];
u32 scene_chunk_flags = 0;
extern s32 D_002209B8;
extern s32 screen_region_effect_pending;
extern s32 scene_draw_callback_list;
extern s32 D_00221218;
extern s32 D_0022121C;
extern s32 D_00221244;
extern s32 D_00221248;
extern s32 loaded_vu1_program;
extern u8 gs_state_cache[];
extern u8 tfrag_drawn_piece_list[];

/* Draws one frame of the transition scene: the parts the chunk flags enable, the queued
   callbacks, particles, objects and screen effects. */
void transition_scene_draw(void) {
    D_00221244 = 0;
    D_00221248 = viewport_layout_for_view(0);
    D_002209B8 = 0;
    view_setup_projection();
    camera_build_view_matrices();
    if (scene_chunk_flags & 1) {
        sky_draw_pass();
    }
    if (scene_chunk_flags & 2) {
        tfrag_draw();
        dma_add_irq_tag(0x02010000);
    }
    if (scene_draw_callback_list != 0) {
        gs_alpha_blend_state_add();
        texture_uploads_frame_begin(1);
        draw_callbacks_run(&scene_draw_callback_list);
        dma_close_draw_section();
        func_004E7BE8();
    }
    if (scene_chunk_flags & 0xC) {
        moby_draw_all();
        dma_add_irq_tag(0x02080000);
    }
    texture_uploads_frame_begin(1);
    if (D_00221218 != 0) {
        draw_callbacks_run(&D_00221218);
    }
    gs_alpha_blend_state_add();
    gs_add_register_write(8, 5, 0);
    gs_add_register_write(0x47, 0x53001, 0);
    flush_cache(0);
    particle_draw_all();
    loaded_vu1_program = 9;
    gs_add_register_write(0x47, 0x5360B, 0);
    vif0_send_chain_once(D_00100AE0);
    flush_cache(0);
    if (scene_chunk_flags & 2) {
        packet_wait_flags(2);
        func_004FE4A0();
        tfrag_apply_lighting(tfrag_drawn_piece_list);
        func_004FE4D8();
        tfrag_patch_gif_tags();
    }
    if (scene_chunk_flags & 0xC) {
        packet_wait_flags(0x10);
        moby_patch_gifs();
    }
    dma_close_draw_section();
    if (D_0022121C != 0) {
        gs_state_cache_begin(gs_state_cache);
        texture_uploads_frame_begin(1);
        draw_callbacks_run(&D_0022121C);
        dma_close_draw_section();
        gs_state_cache_end(gs_state_cache);
    }
    view_load_fog_settings(0);
    screen_effects_refresh_layout();
    vu1_program_packet_append();
    if (D_002209B8 != 0) {
        screen_effects_draw_capture();
        screen_effects_draw_blur_overlay();
    }
    if (screen_region_effect_pending != 0) {
        screen_region_effect_draw();
        screen_region_effect_pending = 0;
    }
    vif_add_clear_write_mask();
}
