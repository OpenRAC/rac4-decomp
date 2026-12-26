/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_get_font_line_metrics(f32 *a, f32 *b, s32 c);
extern void gui_screen_scale_ratio_update(void);
f32 gui_screen_offset_x = 0.0f;
f32 ui_text_scale_x = 1.0f;
f32 ui_text_scale_y = 1.0f;
f32 gui_screen_offset_y = 0.0f;
f32 gui_screen_width = 0.0f;
f32 gui_screen_height = 0.0f;
f32 gui_clip_scale_x = 0.0f;
f32 gui_clip_scale_y = 0.0f;
f32 gui_font_line_height_ratio = 1.0f;
f32 D_00220B00 = 1.0f;

/* Sets up the screen scale globals for mode 0 or 1, reads a pair of floats and stores them divided by `gui_clip_scale_y`. */
void gui_screen_scale_init(s32 arg0) {
    f32 v[2];

    gui_screen_offset_x = 0.0f;
    ui_text_scale_x = 1.0f;
    ui_text_scale_y = 1.0f;
    gui_screen_offset_y = 0.0f;
    switch (arg0) {
    case 0:
        gui_screen_width = 512.0f;
        gui_screen_height = 416.0f;
        gui_clip_scale_x = gui_screen_width;
        gui_clip_scale_y = gui_screen_height;
        break;
    case 1:
        gui_screen_width = 512.0f;
        gui_screen_height = 448.0f;
        gui_clip_scale_x = gui_screen_width;
        gui_clip_scale_y = gui_screen_height;
        break;
    }
    gui_screen_scale_ratio_update();
    v[1] = v[0] = 0.0f;
    gui_get_font_line_metrics(&v[0], &v[1], 1);
    gui_font_line_height_ratio = v[0] / gui_screen_height;
    D_00220B00 = (v[1] + v[0] * 0.5f) / gui_screen_height;
}
