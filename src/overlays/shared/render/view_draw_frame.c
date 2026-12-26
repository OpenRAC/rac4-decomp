/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x460];
    s32 tinted;
    u8 pad464[0x470 - 0x464];
} View;

typedef struct {
    u8 f0;
    u8 f1;
} Pages;

extern u8 D_00100AE0[];
extern s32 game_settings[];
extern s32 current_view;
extern s32 game_state;
extern Pages D_0021DE37;
u8 D_0021E3F4 = 0;
extern s32 D_0021E3F8;
u8 view_screen_overlay_region = 0;
extern u8 moby_preview_active;
extern s32 D_0021FFE4;
extern u8 view_tint_red;
extern u8 view_tint_green;
extern u8 view_tint_blue;
extern u8 view_tint_alpha;
extern s32 screen_capture_effect_flags;
extern s32 D_002202BC;
extern s32 screen_region_effect_pending;
extern s32 screen_effect_index;
extern s32 frame_draw_layer_mask;
extern f32 view_black_fade;
extern f32 view_white_fades;
extern s32 screen_effect_draw_callbacks;
extern s32 D_002221D4;
extern s32 early_draw_callbacks;
extern s32 late_draw_callbacks;
extern s32 name_tag_draw_callbacks;
extern s32 D_002221E4;
extern s32 view_draw_current_view;
extern s32 view_draw_current_layout;
extern s32 quad_draw_context_full;
extern f32 frame_time_fraction;
extern s32 D_002222D8;
extern s32 D_00222304;
extern s32 D_00222D80;
extern View mp_players[];
extern vu0_q D_0023C7E0[];
extern u8 screen_effects_gs_state_cache[];
extern u8 D_0032A4E0[];
extern u8 D_0032BF00[];
extern vu0_q D_004CB160[];

extern void flush_cache(s32);
extern void camera_build_view_matrices(void);
extern void view_load_fog_settings(s32);
extern void occlusion_update(void);
extern void frame_draw_state_setup(void);
extern s32 viewport_layout_for_view(s32);
extern void texture_uploads_frame_begin(s32);
extern void dma_close_draw_section(void);
extern void draw_callbacks_run(s32 *);
extern void func_00449840(void);
extern void screen_fill_color(s32, s32, s32, s32);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void gs_set_blend_mode(s32 *, s32, s32, s32);
extern void screen_copy_buffer_draw(s32);
extern void moby_patch_gifs(void);
extern void moby_draw_all(void);
extern s32 game_state_is_pending(s32);
extern void particle_draw_all(void);
extern void gui_show_page(s32);
extern void tfrag_patch_gif_tags(void);
extern void tfrag_draw(void);
extern void tfrag_apply_lighting(void *);
extern void vif0_send_chain_once(u8 *);
extern void packet_wait_flags(s32);
extern void gs_add_register_write(s32, u64, s32);
extern void dma_add_irq_tag(u32);
extern void screen_effects_refresh_layout(void);
extern void screen_effects_draw_capture(void);
extern void screen_effects_draw_blur_overlay(void);
extern void screen_region_effect_draw(void);
extern void vu1_program_packet_append(void);
extern void vif_add_clear_write_mask(void);
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);
extern void func_L00_0059EEA8(void);
extern void target_markers_draw_queued(s32);
extern void func_L00_005AB748(void);
extern void moby_preview_quads_draw(void);
extern void moby_preview_draw(void);
extern void mark_squares_draw(void);
extern void letterbox_draw(void);
extern void screen_overlay_bands_draw(void);
extern void screen_overlay_region_draw(u8 *);
extern void gs_setup_depth_state(void);
extern void func_L00_005C50F8(void);
extern void func_L00_005C95D0(void);
extern void gui_manager_run_deferred_calls_level(void);
extern void gui_manager_run_deferred_calls_2_level(void);
extern void shrub_patch_gifs_level(void);
extern void shrubs_draw_frame_pass(void);
extern void shrub_instances_compute_light_colors(void *);
extern void tie_apply_texture_overrides_level(void);
extern void frame_draw_object_pass(void);
extern void tie_colors_update(void);
extern void gs_alpha_blend_state_add_mp_menu(void);
extern void gs_draw_screen_columns_level(s32, s32, s32);
extern void screen_effects_draw(void);

/* Builds and runs one frame of a view: every layer that `frame_draw_layer_mask` switches on, the lists of draw
 * callbacks, the menus, the tint and the two fades. Then it takes the time of the frame, waits for each part of the chain and does the
 * work that follows it. */
void view_draw_frame(s32 view) {
    f32 scale;
    s32 mode;
    f32 *fade;

    view_draw_current_view = view;
    view_draw_current_layout = viewport_layout_for_view(view);
    screen_copy_buffer_draw(0);
    camera_build_view_matrices();
    occlusion_update();
    frame_draw_state_setup();
    D_002222D8 = -1;
    screen_capture_effect_flags = 0;
    D_002202BC = 0;
    screen_effects_refresh_layout();
    D_0021FFE4 = 0;
    if (D_00222D80 != 0 && (frame_draw_layer_mask & 1)) {
        gs_setup_depth_state();
    }
    if (frame_draw_layer_mask & 2) {
        tfrag_draw();
    }
    dma_add_irq_tag(0x2010000);
    if (frame_draw_layer_mask & 4) {
        frame_draw_object_pass();
    }
    dma_add_irq_tag(0x2020000);
    if ((frame_draw_layer_mask & 0x20) && screen_effect_draw_callbacks != 0) {
        gs_state_cache_begin(screen_effects_gs_state_cache);
        texture_uploads_frame_begin(1);
        draw_callbacks_run(&screen_effect_draw_callbacks);
        dma_close_draw_section();
        gs_state_cache_end(screen_effects_gs_state_cache);
    }
    if (frame_draw_layer_mask & 8) {
        shrubs_draw_frame_pass();
    }
    dma_add_irq_tag(0x2040000);
    if (view_screen_overlay_region != 0) {
        screen_overlay_region_draw(&view_screen_overlay_region);
    }
    if ((frame_draw_layer_mask & 0x20) && D_002221D4 != 0) {
        gs_state_cache_begin(screen_effects_gs_state_cache);
        texture_uploads_frame_begin(1);
        draw_callbacks_run(&D_002221D4);
        dma_close_draw_section();
        gs_state_cache_end(screen_effects_gs_state_cache);
    }
    if (frame_draw_layer_mask & 0x10) {
        if (game_state == 2) {
            moby_preview_quads_draw();
        } else if (moby_preview_active != 0) {
            moby_preview_draw();
        } else {
            moby_draw_all();
        }
    }
    dma_add_irq_tag(0x2080000);
    texture_uploads_frame_begin(0);
    if (frame_draw_layer_mask & 0x20) {
        gs_state_cache_begin(screen_effects_gs_state_cache);
        if (early_draw_callbacks != 0) {
            draw_callbacks_run(&early_draw_callbacks);
        }
        gs_set_blend_mode(&quad_draw_context_full, 0, 1, 1);
        func_L00_0059EEA8();
        mark_squares_draw();
        gs_state_cache_end(screen_effects_gs_state_cache);
        gs_alpha_blend_state_add_mp_menu();
        gs_add_register_write(8, 5, 0);
        gs_add_register_write(0x47, 0x53001, 0);
        flush_cache(0);
        func_004FE4A0();
        particle_draw_all();
        func_004FE4D8();
        D_002222D8 = 9;
        gs_add_register_write(0x47, 0x5360B, 0);
        if (late_draw_callbacks != 0) {
            gs_state_cache_begin(screen_effects_gs_state_cache);
            draw_callbacks_run(&late_draw_callbacks);
            gs_state_cache_end(screen_effects_gs_state_cache);
        }
        dma_close_draw_section();
        vu1_program_packet_append();
        if (D_0021DE37.f0 != 0) {
            screen_capture_effect_flags |= 1;
        }
        if (screen_capture_effect_flags != 0) {
            screen_effects_draw_capture();
            if (screen_capture_effect_flags != 0) {
                screen_effects_draw_blur_overlay();
            }
        }
        if (screen_region_effect_pending != 0) {
            screen_region_effect_draw();
            screen_region_effect_pending = 0;
        }
        if (screen_effect_index != 0) {
            screen_effects_draw();
        }
        if (D_0021DE37.f1 == 1) {
            gs_draw_screen_columns_level(0x80, 0x80, 0x80);
        } else if (D_0021DE37.f1 == 2) {
            gs_draw_screen_columns_level(0x80, 0x80, 0x64);
        }
        vif_add_clear_write_mask();
        gs_state_cache_begin(screen_effects_gs_state_cache);
        texture_uploads_frame_begin(0);
        if (name_tag_draw_callbacks != 0) {
            draw_callbacks_run(&name_tag_draw_callbacks);
        }
        if (D_002221E4 != 0) {
            draw_callbacks_run(&D_002221E4);
        }
        gs_set_blend_mode(&quad_draw_context_full, 2, 1, 1);
        target_markers_draw_queued(view);
        dma_close_draw_section();
        gs_state_cache_end(screen_effects_gs_state_cache);
    }
    func_L00_005C50F8();
    gs_alpha_blend_state_add_mp_menu();
    if ((frame_draw_layer_mask & 0x180) && game_state_is_pending(3) == 0) {
        texture_uploads_frame_begin(0);
        gs_add_register_write(0x47, 0x33001, 0);
        if (frame_draw_layer_mask & 0x80) {
            gui_manager_run_deferred_calls_level();
            gui_show_page(current_view);
            gui_manager_run_deferred_calls_2_level();
            func_L00_005C95D0();
            letterbox_draw();
        }
        dma_close_draw_section();
    }
    if (frame_draw_layer_mask & 0x40) {
        gs_add_register_write(0x42, 0x8000000044, 0);
        if (((View *)(view * sizeof(View) + (s32)mp_players))->tinted != 0) {
            screen_fill_color(view_tint_red, view_tint_green, view_tint_blue, view_tint_alpha);
        }
        fade = &(&view_black_fade)[view];
        if (*fade > 0.0f) {
            *fade = *fade < 1.0f ? *fade : 1.0f;
            screen_fill_color(0, 0, 0, *fade * 128.0f);
        }
        fade = &(&view_white_fades)[view];
        if (*fade > 0.0f) {
            *fade = *fade < 1.0f ? *fade : 1.0f;
            screen_fill_color(0xFF, 0xFF, 0xFF, *fade * 128.0f);
        }
        if (D_0021E3F4 != 0 && D_0021E3F8 != 0) {
            screen_overlay_bands_draw();
        }
    }
    if (game_state == 2) {
        func_00449840();
    }
    vif0_send_chain_once(D_00100AE0);
    flush_cache(0);
    mode = game_settings[0];
    if (mode != 1) {
        if (mode != 0) {
            if (mode == 2) {
                scale = 0.000052083334f;
            } else {
                scale = 0.0f;
            }
        } else {
            scale = 0.00010416667f;
        }
    } else {
        scale = 0.000086805556f;
    }
    frame_time_fraction = *(volatile u32 *)0x10000800 * scale;
    packet_wait_flags(2);
    if (frame_draw_layer_mask & 2) {
        func_004FE4A0();
        tfrag_apply_lighting(D_0032BF00);
        tfrag_patch_gif_tags();
        func_004FE4D8();
    }
    packet_wait_flags(4);
    if (frame_draw_layer_mask & 4) {
        vu0_q *from = D_0023C7E0;
        vu0_q *to = D_004CB160;

        to[0] = from[0];
        to[1] = from[-1];
        to[2] = from[2];
        func_004FE4A0();
        tie_colors_update();
        func_004FE4D8();
        tie_apply_texture_overrides_level();
    }
    packet_wait_flags(8);
    if (frame_draw_layer_mask & 8) {
        func_004FE4A0();
        shrub_instances_compute_light_colors(D_0032A4E0);
        func_004FE4D8();
        shrub_patch_gifs_level();
    }
    packet_wait_flags(0x10);
    if (frame_draw_layer_mask & 0x10) {
        moby_patch_gifs();
    }
    view_load_fog_settings(view);
    D_00222304 = 0;
    func_L00_005AB748();
}
