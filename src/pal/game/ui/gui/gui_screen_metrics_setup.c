/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern void gui_screen_scale_ratio_update(void);
extern void gui_get_font_line_metrics(f32 *width, f32 *height, s32 mode);

extern s32 screen_info[];

f32 ui_text_scale_x = 1.0f;
f32 ui_text_scale_y = 1.0f;
f32 gui_screen_offset_x = 0.0f;
f32 gui_screen_offset_y = 0.0f;
f32 gui_screen_height = 0.0f;
f32 D_00220B70 = 0.0f;
f32 D_00220B74 = 0.0f;
f32 gui_font_line_height_ratio = 0.0f;
f32 ui_screen_width = 1.0f;
f32 ui_screen_height = 1.0f;
f32 D_00220B84 = 0.0f;
f32 gui_clip_scale_y_pal = 0.0f;
f32 D_00220B94 = 1.0f;
f32 D_00220B98 = 1.0f;

/* Reset the display transform and normalize the measured text size. */
void gui_screen_scale_init(s32 mode)
{
    f32 size[2];

    gui_screen_offset_x = 0.0f;
    ui_text_scale_x = 1.0f;
    ui_text_scale_y = 1.0f;
    gui_screen_offset_y = 0.0f;
    switch (mode) {
    case 0:
        D_00220B84 = gui_screen_height = 512.0f;
        gui_clip_scale_y_pal = D_00220B70 = 416.0f;
        break;
    case 1:
        D_00220B84 = gui_screen_height = 512.0f;
        gui_clip_scale_y_pal = D_00220B70 = 448.0f;
        break;
    }
    gui_screen_scale_ratio_update();
    size[1] = size[0] = 0.0f;
    gui_get_font_line_metrics(&size[0], &size[1], 1);
    D_00220B94 = size[0] / D_00220B70;
    D_00220B98 = (size[1] + size[0] * 0.5f) / D_00220B70;
}

/* Reads the screen width and height, derives the two GUI scale factors from them and updates the
   ratios. */
void gui_screen_metrics_setup(void)
{
    f32 x = screen_info[0];
    f32 y = screen_info[1];
    gui_screen_height = x;
    D_00220B70 = y;
    ui_screen_width = x / D_00220B74 * ui_text_scale_x;
    ui_screen_height = y / gui_font_line_height_ratio * ui_text_scale_y;
    gui_screen_scale_ratio_update();
}
