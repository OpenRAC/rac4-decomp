/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpRect MpRect;
typedef struct MpTextRow MpTextRow;
struct MpTextRow {
    char _p0[0x5C];
    s32 value_element;
};
struct MpRect {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

s32 gui_element_get_rect_level(s32);

/* Zeroes the four rectangle words, asks the value element for its rectangle and returns whether
   that succeeded. */
s32 mp_text_row_get_value_rect(MpTextRow *row, MpRect *rect) {
    s32 temp_a0;
    s32 var_v0;

    rect->f4 = 0;
    rect->f8 = 0;
    rect->fC = 0;
    rect->f0 = 0;
    temp_a0 = row->value_element;
    var_v0 = 0;
    if (temp_a0 != 0) {
        var_v0 = gui_element_get_rect_level(temp_a0);
    }
    return var_v0 != 0;
}
