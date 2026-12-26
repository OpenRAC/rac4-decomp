#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_screen_metrics_setup(void);
f32 ui_text_scale_x = 0;
f32 ui_text_scale_y = 0;

/* Stores the two float arguments into globals `ui_text_scale_x` and `ui_text_scale_y`, then calls `gui_screen_metrics_setup`. */
void gui_set_text_scale(f32 fparg0, f32 fparg1) {
    ui_text_scale_x = fparg0;
    ui_text_scale_y = fparg1;
    gui_screen_metrics_setup();
}
