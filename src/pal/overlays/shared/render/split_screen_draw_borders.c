#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 split_screen_layout_full;
extern u8 widescreen_enabled[];
f32 split_screen_border_pulse_phase = 0;
extern u8 split_screen_image_buffer[];
extern s32 screen_info[];
extern u32 split_screen_player_colors[];
extern f32 view_black_fade;
extern f32 split_screen_fade_view1;

extern void texture_uploads_frame_begin(s32);
extern void viewport_apply_layout(s32);
extern void frame_draw_state_setup(void);
extern void gs_add_register_write(s32, u64, s32);
extern u32 ui_color_pulse_pal(f32 *, u32, f32, u32);
extern s32 pif_texture_register(void *);
extern s32 viewport_layout_for_view(s32);
extern f32 *viewport_get_record(s32);
extern s32 ui_player_get_color_index(s32);
extern void quad_corners_from_rect(void *, f32, f32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void draw_screen_quad_solid(void *, u32, s32);
extern void draw_screen_rect_pal(s32, s32, s32, s32, u64);
extern void font_request_texture_refresh_pal(void);
extern void gui_show_page_pal(s32);
extern void dma_close_draw_section(void);

/* Draws the split-screen overlay after the views: for layout 1 the horizontal divider and, when
   a flag is set, pictures tinted in each player's color with a pulse; for layouts 2 and 3 the
   horizontal and vertical dividers, with a picture in the unused quarter in layout 2. */
void split_screen_draw_borders(void) {
    u8 quad[0x20];
    u32 pulse_color;
    s32 picture;
    s32 glow_picture;
    f32 *viewport;
    u32 player_color;
    s32 empty_picture;

    texture_uploads_frame_begin(0);
    viewport_apply_layout(0);
    frame_draw_state_setup();
    gs_add_register_write(0x47, 0x33001, 0);
    if (split_screen_layout_full == 1) {
        if (widescreen_enabled[0] != 0) {
            pulse_color = ui_color_pulse_pal(&split_screen_border_pulse_phase, 0x80404040, 0.01f, 0xA0D0D0D0);
            picture = pif_texture_register(split_screen_image_buffer);
            glow_picture = pif_texture_register(split_screen_image_buffer + 0x4800);
            viewport = viewport_get_record(viewport_layout_for_view(0));
            player_color = split_screen_player_colors[ui_player_get_color_index(0)] | 0x80000000;
            quad_corners_from_rect(quad, viewport[1] * (f32)screen_info[0], 0.0f, (f32)screen_info[0], (f32)(screen_info[1] >> 1));
            draw_screen_quad_solid(quad, color_mix_pal(player_color, -0x80000000, view_black_fade), picture);
            draw_screen_quad_solid(quad, color_mix_pal(pulse_color, -0x80000000, view_black_fade), glow_picture);
            viewport = viewport_get_record(viewport_layout_for_view(1));
            player_color = split_screen_player_colors[ui_player_get_color_index(1)] | 0x80000000;
            quad_corners_from_rect(quad, 0.0f, (f32)((screen_info[1] >> 1) + 1), viewport[0] * (f32)screen_info[0], (f32)screen_info[1]);
            draw_screen_quad_solid(quad, color_mix_pal(player_color, -0x80000000, split_screen_fade_view1), picture);
            draw_screen_quad_solid(quad, color_mix_pal(pulse_color, -0x80000000, split_screen_fade_view1), glow_picture);
        }
        draw_screen_rect_pal(screen_info[1] >> 1, (screen_info[1] >> 1) + 1, 0, screen_info[0], 0x80000000);
    } else if (split_screen_layout_full == 2) {
        draw_screen_rect_pal((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, screen_info[0], 0x80000000);
        draw_screen_rect_pal(0, screen_info[1], (screen_info[0] >> 1) - 1, screen_info[0] >> 1, 0x80000000);
        empty_picture = pif_texture_register(split_screen_image_buffer);
        quad_corners_from_rect(quad, (f32)(screen_info[0] >> 1), 0.0f, (f32)screen_info[0], (f32)((screen_info[1] >> 1) - 1));
        draw_screen_quad_solid(quad, 0x80808080, empty_picture);
    } else if (split_screen_layout_full == 3) {
        draw_screen_rect_pal(0, screen_info[1], 0xFF, 0x100, 0x80000000);
        draw_screen_rect_pal((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, 0x200, 0x80000000);
    }
    font_request_texture_refresh_pal();
    gui_show_page_pal(4);
    dma_close_draw_section();
}
