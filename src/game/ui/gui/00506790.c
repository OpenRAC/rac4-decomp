#include "common.h"
#include "names/game.h"
extern s32 func_005081B0(u32, s32), gui_element_set_color(u32, u32);
extern s32 gui_element_set_size(u32, f32, f32), gui_element_set_position(u32, f32, f32), func_00504C80(u32, f32);
static inline s32 combine(s32 a, s32 b)
{
    return a & b;
}
/* Adds a sprite element under the key to the current page and sets its color, size, position and
   frame. Returns 1 only when every step succeeds. */
s32 func_00506790(u32 key, s32 option, u32 color, f32 x, f32 y, f32 width, f32 height, f32 frame)
{
    s32 added = func_005081B0(key, option);
    s32 result = gui_element_set_color(key, color) != 0;
    if (!added)
        result = 0;
    result = combine(result, gui_element_set_size(key, width, height) != 0);
    result = combine(result, gui_element_set_position(key, x, y) != 0);
    result = combine(result, func_00504C80(key, frame) != 0);
    return result;
}
