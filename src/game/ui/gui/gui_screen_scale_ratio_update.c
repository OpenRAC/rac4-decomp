/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

f32 gui_screen_width = 0;
f32 gui_screen_height = 0;
f32 gui_clip_scale_x = 0;
f32 gui_clip_scale_y = 0;
f32 gui_width_to_clip_ratio = 0;
f32 gui_height_to_clip_ratio = 0;

/* Stores `gui_screen_width` / `gui_clip_scale_x` and `gui_screen_height` / `gui_clip_scale_y` in `gui_width_to_clip_ratio` and `gui_height_to_clip_ratio`. */
void gui_screen_scale_ratio_update(void) {
    f32 a = gui_screen_width;
    f32 b = gui_clip_scale_x;
    f32 c = gui_screen_height;
    f32 d = gui_clip_scale_y;

    gui_width_to_clip_ratio = a / b;
    gui_height_to_clip_ratio = c / d;
}
