#include "common.h"
#include "names/pal/levels.h"

s32 gui_element_set_alignment_by_id_level(s32 handle, u32 a, u32 b);

/* Sets the alignment of all the field's elements and returns whether any accepted it. */
s32 mp_text_field_set_alignment(void *field, u32 alignment, u32 value) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 var_s3;

    temp_a0 = (*(s32 *)((s8 *)(field) + (0x14)));
    var_s3 = 0;
    if (temp_a0 != 0) {
        var_s3 = gui_element_set_alignment_by_id_level(temp_a0, alignment, value);
    }
    temp_a0_2 = (*(s32 *)((s8 *)(field) + (0x5C)));
    if (temp_a0_2 != 0) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_2, alignment, value);
    }
    temp_a0_3 = (*(s32 *)((s8 *)(field) + (0x12C)));
    if (temp_a0_3 != -1) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_3, alignment, value);
    }
    temp_a0_4 = (*(s32 *)((s8 *)(field) + (0x130)));
    if (temp_a0_4 != -1) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_4, alignment, value);
    }
    temp_a0_5 = (*(s32 *)((s8 *)(field) + (0x134)));
    if (temp_a0_5 != -1) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_5, alignment, value);
    }
    temp_a0_6 = (*(s32 *)((s8 *)(field) + (0x138)));
    if (temp_a0_6 != -1) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_6, alignment, value);
    }
    temp_a0_7 = (*(s32 *)((s8 *)(field) + (0x13C)));
    if (temp_a0_7 != -1) {
        var_s3 |= gui_element_set_alignment_by_id_level(temp_a0_7, alignment, value);
    }
    return var_s3 != 0;
}
