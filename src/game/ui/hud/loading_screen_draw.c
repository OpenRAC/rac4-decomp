/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x20];
    vu0_q position;
    f32 angle[4];
    u8 pad040[0xA68 - 0x40];
    u8 split;
    u8 overlay;
} Loading;

extern Loading loading_screen;
extern vu0_q camera_view_axes[];
extern s32 screen_info[];
extern s32 font_current;
s32 loading_screen_image_vram_address = 0;
u8 loading_screen_image_upload_pending = 0;
u8 *loading_screen_image_buffer = 0;
s32 loading_screen_half_width_initialized = 0;
s32 loading_screen_half_width = 0;
s32 loading_screen_center_y_initialized = 0;
s32 loading_screen_half_height = 0;

extern void font_select(s32);
extern void screen_copy_buffer_draw(s32);
extern void frame_draw_state_setup(void);
extern void gs_add_register_write(s32, u64, s32);
extern void texture_add_upload(u8 *, s32, s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void camera_build_view_matrices(void);
extern void texture_uploads_frame_begin(s32);
extern void screen_fill_color(s32, s32, s32, s32);
extern void loading_screen_panel_draw(void);
extern void loading_screen_borders_draw(void);
extern void dma_close_draw_section(void);
extern void loading_screen_icons_draw(void);
extern void loading_screen_lines_draw(void);
extern void loading_screen_titles_draw(void);
extern void hud_moby_draw(void);
extern void packet_wait_flags(s32);
extern void moby_patch_gifs(void);
/* Three angles to a basis that is a matrix on the stack. Rows go through make_row (three floats in, one quadword out).
 * Written straight into vu0_join as in euler.h, the zero lanes are shared wrongly: func_L05_004A0440 is 4 bytes short.
 * For a matrix behind a pointer or in an object keep euler.h / euler_part.h: there make_row is 3 words worse (func_L01_0048AA08).
 * Exact: func_L05_004A0440, func_L01_004DD4D8. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Draws one frame of the loading screen: the backdrop picture, then the scene seen from the loading camera. */
void loading_screen_draw(void) {
    s32 saved_font = font_current;
    f32 *angle;

    font_select(0);
    screen_copy_buffer_draw(0);
    frame_draw_state_setup();
    gs_add_register_write(0x47, 0x33001, 0);
    if (loading_screen_image_upload_pending) {
        loading_screen_image_vram_address = 0x300000;
        texture_add_upload(loading_screen_image_buffer + 0x10, 0x300000, 0x200, 0x200);
        loading_screen_image_upload_pending = 0;
    }
    if (loading_screen_image_vram_address) {
        u64 texture = (loading_screen_image_vram_address >> 8) | 0x24020000 | 0x8000000640000000ULL;

        gfx_draw_sprite(0, 0, 0x200, screen_info[1], 0, 0, 0x200, 0x200, 0x80808080, texture);
    }
    angle = loading_screen.angle;
    euler_basis(camera_view_axes, angle);
    camera_view_axes[-2] = *(vu0_q *)(angle - 4);
    camera_build_view_matrices();
    if (loading_screen_half_width_initialized == 0) {
        loading_screen_half_width_initialized = 1;
        loading_screen_half_width = screen_info[0] >> 1;
    }
    if (loading_screen_center_y_initialized == 0) {
        loading_screen_center_y_initialized = 1;
        loading_screen_half_height = screen_info[1] >> 1;
    }
    texture_uploads_frame_begin(1);
    if (loading_screen.overlay) {
        screen_fill_color(0, 0, 0, 0x40);
        gs_add_register_write(0x47, 0x33001, 0);
        loading_screen_panel_draw();
    }
    loading_screen_borders_draw();
    dma_close_draw_section();
    if (loading_screen.split) {
        texture_uploads_frame_begin(1);
        if (loading_screen.overlay) {
            loading_screen_icons_draw();
            loading_screen_lines_draw();
        }
        loading_screen_titles_draw();
        dma_close_draw_section();
    }
    hud_moby_draw();
    packet_wait_flags(0x10);
    moby_patch_gifs();
    font_select(saved_font);
}
