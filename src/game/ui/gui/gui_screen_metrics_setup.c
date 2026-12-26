/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
f32 ui_text_scale_x = 0.0f;
f32 ui_text_scale_y = 0.0f;
f32 gui_screen_width = 0.0f;
f32 gui_screen_height = 0.0f;
f32 gui_reference_width = 0.0f;
f32 gui_reference_height = 0.0f;
f32 ui_screen_width = 0.0f;
f32 ui_screen_height = 0.0f;
extern void gui_screen_scale_ratio_update(void);

/* Reads the screen width and height, derives the two GUI scale factors from them and updates the
   ratios. */
void gui_screen_metrics_setup(void)
{
    f32 x = screen_info[0];
    f32 y = screen_info[1];
    gui_screen_width = x;
    gui_screen_height = y;
    ui_screen_width = x / gui_reference_width * ui_text_scale_x;
    ui_screen_height = y / gui_reference_height * ui_text_scale_y;
    gui_screen_scale_ratio_update();
}
