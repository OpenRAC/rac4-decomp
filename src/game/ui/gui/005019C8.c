/* cflags: @divpad */
#include "common.h"
#include "names/game_data.h"

extern void func_004571C0(f32 *a, f32 *b, s32 c);
extern void func_00501988(void);
f32 D_00220ACC = 0.0f;
f32 ui_text_scale_x = 1.0f;
f32 ui_text_scale_y = 1.0f;
f32 D_00220AD0 = 0.0f;
f32 gui_screen_width = 0.0f;
f32 gui_screen_height = 0.0f;
f32 D_00220AEC = 0.0f;
f32 D_00220AF0 = 0.0f;
f32 D_00220AFC = 1.0f;
f32 D_00220B00 = 1.0f;

/* Sets up the screen scale globals for mode 0 or 1, reads a pair of floats and stores them divided by D_00220AF0. */
void func_005019C8(s32 arg0) {
    f32 v[2];

    D_00220ACC = 0.0f;
    ui_text_scale_x = 1.0f;
    ui_text_scale_y = 1.0f;
    D_00220AD0 = 0.0f;
    switch (arg0) {
    case 0:
        gui_screen_width = 512.0f;
        gui_screen_height = 416.0f;
        D_00220AEC = gui_screen_width;
        D_00220AF0 = gui_screen_height;
        break;
    case 1:
        gui_screen_width = 512.0f;
        gui_screen_height = 448.0f;
        D_00220AEC = gui_screen_width;
        D_00220AF0 = gui_screen_height;
        break;
    }
    func_00501988();
    v[1] = v[0] = 0.0f;
    func_004571C0(&v[0], &v[1], 1);
    D_00220AFC = v[0] / gui_screen_height;
    D_00220B00 = (v[1] + v[0] * 0.5f) / gui_screen_height;
}
