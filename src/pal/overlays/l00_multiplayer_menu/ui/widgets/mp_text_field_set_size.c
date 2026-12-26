#include "common.h"
#include "names/pal/levels.h"

s32 gui_element_set_size_level(s32 handle, f32 a, f32 b);

/* Sets the size of all the field's elements and returns whether any accepted it. */
s32 mp_text_field_set_size(void *field, f32 width, f32 height) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 var_s1;

    var_s1 = 0;
    temp_a0 = (*(s32 *)((s8 *)(field) + (0x14)));
    if (temp_a0 != 0) {
        var_s1 = gui_element_set_size_level(temp_a0, width, height);
    }
    temp_a0_2 = (*(s32 *)((s8 *)(field) + (0x5C)));
    if (temp_a0_2 != 0) {
        var_s1 |= gui_element_set_size_level(temp_a0_2, width, height);
    }
    temp_a0_3 = (*(s32 *)((s8 *)(field) + (0x12C)));
    if (temp_a0_3 != -1) {
        var_s1 |= gui_element_set_size_level(temp_a0_3, width, height);
    }
    temp_a0_4 = (*(s32 *)((s8 *)(field) + (0x130)));
    if (temp_a0_4 != -1) {
        var_s1 |= gui_element_set_size_level(temp_a0_4, width, height);
    }
    temp_a0_5 = (*(s32 *)((s8 *)(field) + (0x134)));
    if (temp_a0_5 != -1) {
        var_s1 |= gui_element_set_size_level(temp_a0_5, width, height);
    }
    temp_a0_6 = (*(s32 *)((s8 *)(field) + (0x138)));
    if (temp_a0_6 != -1) {
        var_s1 |= gui_element_set_size_level(temp_a0_6, width, height);
    }
    temp_a0_7 = (*(s32 *)((s8 *)(field) + (0x13C)));
    if (temp_a0_7 != -1) {
        var_s1 |= gui_element_set_size_level(temp_a0_7, width, height);
    }
    return var_s1 != 0;
}
