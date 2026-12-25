/* cflags: @divpad */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
f32 ui_text_scale_x = 0.0f;
f32 ui_text_scale_y = 0.0f;
f32 gui_screen_width = 0.0f;
f32 gui_screen_height = 0.0f;
f32 D_00220ADC = 0.0f;
f32 D_00220AE0 = 0.0f;
f32 ui_screen_width = 0.0f;
f32 ui_screen_height = 0.0f;
extern void func_00501988(void);

/* Reads the screen width and height, derives the two GUI scale factors from them and updates the
   ratios. */
void func_00501AA0(void)
{
    f32 x = screen_info[0];
    f32 y = screen_info[1];
    gui_screen_width = x;
    gui_screen_height = y;
    ui_screen_width = x / D_00220ADC * ui_text_scale_x;
    ui_screen_height = y / D_00220AE0 * ui_text_scale_y;
    func_00501988();
}
