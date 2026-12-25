#include "common.h"
#include "names/game_data.h"

extern void func_00501AA0(void);
f32 ui_text_scale_x = 0;
f32 ui_text_scale_y = 0;

/* Stores the two float arguments into globals `ui_text_scale_x` and `ui_text_scale_y`, then calls func_00501AA0. */
void func_00501B08(f32 fparg0, f32 fparg1) {
    ui_text_scale_x = fparg0;
    ui_text_scale_y = fparg1;
    func_00501AA0();
}
