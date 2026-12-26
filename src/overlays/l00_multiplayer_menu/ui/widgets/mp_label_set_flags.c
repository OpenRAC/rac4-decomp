/* If the word at offset 0x14 is nonzero call the helper with it; otherwise return zero. */
#include "common.h"
#include "names/levels.h"

typedef struct MpLabel MpLabel;
struct MpLabel {
    char _p0[0x14];
    s32 element;
};

s32 gui_element_set_flags_level(s32);

/* Sets the flags of the label element if it exists and returns the result, else 0. */
s32 mp_label_set_flags(MpLabel *label) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = label->element;
    var_v0 = 0;
    if (temp_a0 != 0) {
        var_v0 = gui_element_set_flags_level(temp_a0);
    }
    return var_v0;
}
