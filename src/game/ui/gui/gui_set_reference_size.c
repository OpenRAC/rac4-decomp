#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_screen_metrics_setup(void);
f32 gui_reference_width = 0;
f32 gui_reference_height = 0;

/* Stores the two float arguments into globals `gui_reference_width` and `gui_reference_height`, then calls `gui_screen_metrics_setup`. */
void gui_set_reference_size(f32 fparg0, f32 fparg1) {
    gui_reference_width = fparg0;
    gui_reference_height = fparg1;
    gui_screen_metrics_setup();
}
