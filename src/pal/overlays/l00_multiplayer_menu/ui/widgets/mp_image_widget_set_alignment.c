#include "common.h"
#include "names/pal/levels.h"

s32 gui_element_set_alignment_by_id_level(s32 handle, u32 a, u32 b);

/* Sets the alignment on the frame element and both sprite elements; returns 1. */
s32 mp_image_widget_set_alignment(void *widget, u32 alignment, u32 value) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = (*(s32 *)((s8 *)(widget) + (0x5C)));
    if (temp_a0 != 0) {
        gui_element_set_alignment_by_id_level(temp_a0, alignment, value);
    }
    temp_a0_2 = (*(s32 *)((s8 *)(widget) + (0x64)));
    if (temp_a0_2 != -1) {
        gui_element_set_alignment_by_id_level(temp_a0_2, alignment, value);
    }
    temp_a0_3 = (*(s32 *)((s8 *)(widget) + (0x68)));
    if (temp_a0_3 != -1) {
        gui_element_set_alignment_by_id_level(temp_a0_3, alignment, value);
    }
    return 1;
}
