#include "common.h"
#include "names/game.h"

void ui_anim_get_rect(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5);
void ui_list_row_get_size(void *arg0, s32 arg1, f32 *arg2, f32 *arg3);

/* Gets the rectangle of the list's selected row: the list's rectangle with the vertical position
   and height narrowed to that row. */
void ui_list_get_selected_rect(void *list, f32 *x, f32 *y, f32 *width, f32 *height)
{
    f32 row_width;
    f32 row_height;
    f32 value;
    s32 offset;

    ui_anim_get_rect(list, x, y, width, height, 0);
    ui_list_row_get_size(list, *(s32 *)((u32)list + 0x54), &row_width, &row_height);
    value = *y - *height * 0.5f;
    *y = value;
    offset = *(s32 *)((u32)list + 0x54) * 0x18;
    value += *(f32 *)((u32)list + 0x5C) -
             *(f32 *)(offset + *(u32 *)((u32)list + 0x34) + 0x10);
    *y = value;
    *height = row_height;
}
