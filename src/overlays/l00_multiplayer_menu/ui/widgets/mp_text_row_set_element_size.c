#include "common.h"
#include "names/levels.h"

extern s32 gui_element_set_size_level(s32, f32, f32);

// Run `gui_element_set_size_level` on the handles at +0x14 and +0x5C (those that are set) with
// x and y; return 1 when either call returned nonzero.
s32 mp_text_row_set_element_size(u8 *object, f32 x, f32 y) {
    s32 result = 0;
    s32 value = *(s32 *)(object + 0x14);
    if (value != 0) result = gui_element_set_size_level(value, x, y);
    value = *(s32 *)(object + 0x5C);
    if (value != 0) result |= gui_element_set_size_level(value, x, y);
    return result != 0;
}
