/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_004EE368(s32 arg0, f32 *x, f32 *y, f32 a, f32 b, f32 c, f32 d);
extern f32 ui_screen_width;
extern f32 ui_screen_height;

/* Computes a sprite widget's rectangle: its size from the sprite, centered at the widget's
   fraction of parent_rect. */
void ui_sprite_widget_get_rect(u8 *widget, f32 *parent_rect, f32 *out_rect) {
    f32 size[2];
    f32 center_x = (parent_rect[2] - parent_rect[0]) * *(f32 *)(widget + 0x14) + parent_rect[0];
    f32 center_y = (parent_rect[3] - parent_rect[1]) * *(f32 *)(widget + 0x18) + parent_rect[1];
    f32 width;
    f32 height;

    size[0] = 1.0f;
    size[1] = 1.0f;
    func_004EE368(*(s32 *)(widget + 0x4C), &size[0], &size[1], *(f32 *)(widget + 0x1C), *(f32 *)(widget + 0x20), *(f32 *)(widget + 0x40), *(f32 *)(widget + 0x44));
    width = size[0];
    width = width / ui_screen_width;
    height = size[1];
    height = height / ui_screen_height;
    size[0] = width;
    size[1] = height;
    out_rect[0] = center_x - width * 0.5f;
    out_rect[2] = center_x + width * 0.5f;
    out_rect[1] = center_y - height * 0.5f;
    out_rect[3] = center_y + height * 0.5f;
}
