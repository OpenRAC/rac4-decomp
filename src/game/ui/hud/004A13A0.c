#include "common.h"

void func_004A0D78(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5);
void func_004A0F98(void *arg0, s32 arg1, f32 *arg2, f32 *arg3);

/* Gets the rectangle of the list's selected row: the list's rectangle with the vertical position
   and height narrowed to that row. */
void func_004A13A0(void *list, f32 *x, f32 *y, f32 *width, f32 *height)
{
    f32 row_width;
    f32 row_height;
    f32 value;
    s32 offset;

    func_004A0D78(list, x, y, width, height, 0);
    func_004A0F98(list, *(s32 *)((u32)list + 0x54), &row_width, &row_height);
    value = *y - *height * 0.5f;
    *y = value;
    offset = *(s32 *)((u32)list + 0x54) * 0x18;
    value += *(f32 *)((u32)list + 0x5C) -
             *(f32 *)(offset + *(u32 *)((u32)list + 0x34) + 0x10);
    *y = value;
    *height = row_height;
}
