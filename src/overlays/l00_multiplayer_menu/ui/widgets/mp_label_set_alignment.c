/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpLabel MpLabel;
struct MpLabel {
    char _p0[0x14];
    s32 element;
};

s32 func_0069CE38(s32);

/* Sets the alignment of the label element if it exists and returns the result, else 0. */
s32 mp_label_set_alignment(MpLabel *label) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = label->element;
    var_v0 = 0;
    if (temp_a0 != 0) {
        var_v0 = func_0069CE38(temp_a0);
    }
    return var_v0;
}
