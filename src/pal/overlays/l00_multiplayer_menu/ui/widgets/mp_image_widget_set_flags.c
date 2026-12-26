#include "common.h"
#include "names/pal/levels.h"

s32 gui_element_set_flags_level(s32 handle, s32 a, s32 b);

/* Sets the flags on the frame element and both sprite elements; returns 1. */
s32 mp_image_widget_set_flags(void *widget, s32 flags, s32 value) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = (*(s32 *)((s8 *)(widget) + (0x5C)));
    if (temp_a0 != 0) {
        gui_element_set_flags_level(temp_a0, flags, value);
    }
    temp_a0_2 = (*(s32 *)((s8 *)(widget) + (0x64)));
    if (temp_a0_2 != -1) {
        gui_element_set_flags_level(temp_a0_2, flags, value);
    }
    temp_a0_3 = (*(s32 *)((s8 *)(widget) + (0x68)));
    if (temp_a0_3 != -1) {
        gui_element_set_flags_level(temp_a0_3, flags, value);
    }
    return 1;
}
