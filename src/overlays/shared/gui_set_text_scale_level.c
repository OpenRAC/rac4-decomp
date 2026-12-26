#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void gui_screen_metrics_setup(void);
f32 mp_font_scale_x = 0;
f32 mp_font_scale_y = 0;

/* Stores the two float arguments into globals `mp_font_scale_x` and `mp_font_scale_y`, then calls `gui_screen_metrics_setup`. */
void gui_set_text_scale_level(f32 fparg0, f32 fparg1) {
    mp_font_scale_x = fparg0;
    mp_font_scale_y = fparg1;
    gui_screen_metrics_setup();
}
