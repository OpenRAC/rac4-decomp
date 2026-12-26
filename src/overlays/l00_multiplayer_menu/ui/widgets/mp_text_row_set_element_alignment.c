#include "common.h"
#include "names/levels.h"

extern s32 gui_element_set_alignment_by_id_level(s32, s32, s32);

// Run `gui_element_set_alignment_by_id_level` on the handles at +0x14 and +0x5C (those that are set) with
// the two parameters; return 1 when either call returned nonzero.
s32 mp_text_row_set_element_alignment(u8 *object, s32 param_a, s32 param_b) {
    s32 result = 0;
    s32 value = *(s32 *)(object + 0x14);
    if (value != 0) result = gui_element_set_alignment_by_id_level(value, param_a, param_b);
    value = *(s32 *)(object + 0x5C);
    if (value != 0) result |= gui_element_set_alignment_by_id_level(value, param_a, param_b);
    return result != 0;
}
