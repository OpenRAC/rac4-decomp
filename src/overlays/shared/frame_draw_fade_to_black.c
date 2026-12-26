/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern f32 view_black_fade;
extern f32 D_0023C6F0[];

extern void gs_add_register_write(s32, u64, s32);
extern void texture_uploads_frame_begin(s32);
extern void screen_captured_image_restore(void);
extern void screen_fill_color(s32, s32, s32, s32);
extern s32 viewport_layout_for_view(s32);
extern void viewport_apply_layout(s32);
extern void gui_manager_run_deferred_calls_level(void);
extern void gui_show_page(s32);
extern void gui_manager_run_deferred_calls_2_level(void);
extern void dma_close_draw_section(void);
extern void hud_moby_draw(void);
extern void packet_wait_flags(s32);
extern void moby_patch_gifs(void);
extern void font_request_texture_refresh(void);
extern void func_L00_005AB748(void);

/* Clamps `view_black_fade` to 1 and passes it times 128 to `screen_fill_color` when above 0.001, runs the per-player calls for each of *`hero_count_ptr` players, then the closing sequence with index 4. */
void frame_draw_fade_to_black(void)
{
    s32 i;

    gs_add_register_write(0x47, 0x33001, 0);
    texture_uploads_frame_begin(0);
    screen_captured_image_restore();
    if (view_black_fade > 0.001f) {
        view_black_fade = view_black_fade < 1.0f ? view_black_fade : 1.0f;
        screen_fill_color(0, 0, 0, (s32)(view_black_fade * 128.0f));
    }
    D_0023C6F0[0] = 0.62f;
    for (i = 0; i < *hero_count_ptr; i++) {
        viewport_apply_layout(viewport_layout_for_view(i));
        gui_manager_run_deferred_calls_level();
        gui_show_page(i);
        gui_manager_run_deferred_calls_2_level();
    }
    dma_close_draw_section();
    hud_moby_draw();
    packet_wait_flags(0x10);
    moby_patch_gifs();
    gs_add_register_write(0x47, 0x33001, 0);
    texture_uploads_frame_begin(0);
    font_request_texture_refresh();
    func_L00_005AB748();
    viewport_apply_layout(0);
    gui_manager_run_deferred_calls_level();
    gui_show_page(4);
    gui_manager_run_deferred_calls_2_level();
    dma_close_draw_section();
}
