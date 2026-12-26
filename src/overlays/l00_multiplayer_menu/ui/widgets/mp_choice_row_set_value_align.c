/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpChoiceRow MpChoiceRow;
struct MpChoiceRow {
    char _p0[0x5C];
    s32 value_element;
};

s32 gui_element_set_alignment_by_id_level(s32, s32, s32);

/* Maps -1, 1, 0 to alignment codes 1, 2, 3 and applies it to the value element. */
void mp_choice_row_set_value_align(MpChoiceRow *row, s32 alignment) {
    s32 temp_a0;
    s32 var_a1;

    var_a1 = alignment;
    switch (var_a1) {
    case -1:
        var_a1 = 1;
        break;
    case 1:
        var_a1 = 2;
        break;
    case 0:
        var_a1 = 3;
        break;
    }
    temp_a0 = row->value_element;
    if (temp_a0 != 0) {
        gui_element_set_alignment_by_id_level(temp_a0, var_a1, 3);
    }
}
