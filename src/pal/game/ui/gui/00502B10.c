/* cflags: @divpad */
#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern void func_005029F8(void);
extern void func_004579D8(f32 *width, f32 *height, s32 mode);

extern s32 screen_info[];

f32 ui_text_scale_x = 1.0f;
f32 ui_text_scale_y = 1.0f;
f32 D_00220B64 = 0.0f;
f32 D_00220B68 = 0.0f;
f32 gui_screen_height = 0.0f;
f32 D_00220B70 = 0.0f;
f32 D_00220B74 = 0.0f;
f32 D_00220B78 = 0.0f;
f32 ui_screen_width = 1.0f;
f32 ui_screen_height = 1.0f;
f32 D_00220B84 = 0.0f;
f32 D_00220B88 = 0.0f;
f32 D_00220B94 = 1.0f;
f32 D_00220B98 = 1.0f;

/* Reset the display transform and normalize the measured text size. */
void func_00502A38(s32 mode)
{
    f32 size[2];

    D_00220B64 = 0.0f;
    ui_text_scale_x = 1.0f;
    ui_text_scale_y = 1.0f;
    D_00220B68 = 0.0f;
    switch (mode) {
    case 0:
        D_00220B84 = gui_screen_height = 512.0f;
        D_00220B88 = D_00220B70 = 416.0f;
        break;
    case 1:
        D_00220B84 = gui_screen_height = 512.0f;
        D_00220B88 = D_00220B70 = 448.0f;
        break;
    }
    func_005029F8();
    size[1] = size[0] = 0.0f;
    func_004579D8(&size[0], &size[1], 1);
    D_00220B94 = size[0] / D_00220B70;
    D_00220B98 = (size[1] + size[0] * 0.5f) / D_00220B70;
}

/* Reads the screen width and height, derives the two GUI scale factors from them and updates the
   ratios. */
void func_00502B10(void)
{
    f32 x = screen_info[0];
    f32 y = screen_info[1];
    gui_screen_height = x;
    D_00220B70 = y;
    ui_screen_width = x / D_00220B74 * ui_text_scale_x;
    ui_screen_height = y / D_00220B78 * ui_text_scale_y;
    func_005029F8();
}
