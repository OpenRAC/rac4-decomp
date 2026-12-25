/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/game_data.h"

f32 gui_screen_width = 0;
f32 gui_screen_height = 0;
f32 D_00220AEC = 0;
f32 D_00220AF0 = 0;
f32 D_00220AF4 = 0;
f32 D_00220AF8 = 0;

/* Stores `gui_screen_width` / D_00220AEC and `gui_screen_height` / D_00220AF0 in D_00220AF4 and D_00220AF8. */
void func_00501988(void) {
    f32 a = gui_screen_width;
    f32 b = D_00220AEC;
    f32 c = gui_screen_height;
    f32 d = D_00220AF0;

    D_00220AF4 = a / b;
    D_00220AF8 = c / d;
}
