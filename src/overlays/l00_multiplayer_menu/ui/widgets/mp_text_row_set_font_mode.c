/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpTextRow MpTextRow;
struct MpTextRow {
    char _p0[0x14];
    s32 label_element;
    char _p18[0x44];
    s32 value_element;
    char _p60[0xCC];
    s32 font_mode;
};

s32 func_0069D6C0(s32, s32);

/* Stores the mode at +0x12C, sets font 2 on the label and value elements and returns 1. */
s32 mp_text_row_set_font_mode(MpTextRow *row, s32 mode) {
    s32 temp_a0;
    s32 temp_a0_2;

    row->font_mode = mode;
    temp_a0 = row->label_element;
    if (temp_a0 != 0) {
        func_0069D6C0(temp_a0, 2);
    }
    temp_a0_2 = row->value_element;
    if (temp_a0_2 != 0) {
        func_0069D6C0(temp_a0_2, 2);
    }
    return 1;
}
