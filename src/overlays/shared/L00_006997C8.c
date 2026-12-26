#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

extern void gui_screen_metrics_setup(void);
f32 gui_reference_width_level = 0;
f32 gui_reference_height_level = 0;

/* Stores the two float arguments into globals `gui_reference_width_level` and `gui_reference_height_level`, then calls `gui_screen_metrics_setup`. */
void func_L00_006997C8(f32 fparg0, f32 fparg1) {
    gui_reference_width_level = fparg0;
    gui_reference_height_level = fparg1;
    gui_screen_metrics_setup();
}
