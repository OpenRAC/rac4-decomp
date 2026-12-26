/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    f32 scaleX;
    f32 scaleY;
    f32 centerX;
    f32 centerY;
    s32 mode;
    f32 zoom;
} ViewLayout;

typedef struct {
    u8 pad0[0xB0];
    f32 zoom;
    u8 padB4[0x1A0 - 0xB4];
    vu0_q center;
    u8 pad1B0[0x210 - 0x1B0];
    f32 half_width;
    f32 half_height;
    f32 farW;
    f32 farH;
    u8 pad220[0x240 - 0x220];
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 pad250[0x268 - 0x250];
    s32 mode;
} ViewProjectionState;

typedef struct {
    s32 w;
    s32 h;
    s32 center_x;
    s32 cy;
    s32 gs_x0;
    s32 y0;
    s32 gs_x1;
    s32 y1;
} ScreenInfo;

typedef struct {
    u8 pad[0x150];
    s16 width, height;
} Display;

extern Display display_settings;
extern ScreenInfo screen_info;
extern ViewProjectionState view_projection_state;
extern s32 current_view;
extern s32 D_0021EA98[2];
extern s32 D_0021EA94;
extern void *viewport_get_record(s32);
extern void screen_info_update_pixel_size(void);
extern void gs_add_scissor(s32, s32, s32, s32);
extern void view_setup_projection(void);
extern void lod_set_distances_for_zoom(s32);

/* Sets up the screen for a view layout: the viewport size and rectangle, the scissor, and the
   view's center, half sizes and zoom. */
void viewport_apply_layout(s32 layout_index) {
    ViewLayout *layout = viewport_get_record(layout_index);
    s16 screen_w, screen_h;
    f32 fw, fh;

    screen_info.w = (s32)((f32)display_settings.width * layout->scaleX);
    screen_info.h = (s32)((f32)display_settings.height * layout->scaleY);
    screen_w = display_settings.width;
    screen_h = display_settings.height;
    screen_info.center_x = (s32)(screen_w * (layout->centerX + 0.5f));
    screen_info.cy = (s32)(screen_h * (layout->centerY + 0.5f));
    screen_info.gs_x0 = (screen_info.center_x + (0x800 - (screen_w >> 1)) - (screen_info.w >> 1)) * 16;
    screen_info.y0 = (screen_info.cy + (0x800 - (screen_h >> 1)) - (screen_info.h >> 1)) * 16;
    screen_info.gs_x1 = screen_info.gs_x0 + screen_info.w * 16;
    screen_info.y1 = screen_info.y0 + screen_info.h * 16;
    screen_info_update_pixel_size();

    screen_w = display_settings.width;
    screen_h = display_settings.height;
    view_projection_state.left = (s32)(screen_w * layout->left);
    view_projection_state.right = (s32)(screen_w * layout->right) - 1;
    view_projection_state.top = (s32)(screen_h * layout->top);
    view_projection_state.bottom = (s32)(screen_h * layout->bottom) - 1;
    gs_add_scissor(view_projection_state.left, view_projection_state.right, view_projection_state.top, view_projection_state.bottom);

    view_projection_state.mode = layout->mode;
    view_projection_state.zoom = view_projection_state.zoom * layout->zoom;
    fw = display_settings.width;
    fh = display_settings.height;
    view_projection_state.half_width = fw * (layout->scaleX * 0.5f);
    view_projection_state.half_height = fh * (layout->scaleY * 0.5f);
    view_projection_state.farW = view_projection_state.half_width * 4.0f;
    view_projection_state.farH = view_projection_state.half_height * 4.0f;
    view_projection_state.center = vu0_set_xy(view_projection_state.center,
        vu0_join(vu0_pair_floats(fw * layout->centerX + 2048.0f, fh * layout->centerY + 2048.0f), vu0_pair_const_q(0, 0)));
    view_setup_projection();
    D_0021EA94 = D_0021EA98[current_view];
    lod_set_distances_for_zoom(0);
}
