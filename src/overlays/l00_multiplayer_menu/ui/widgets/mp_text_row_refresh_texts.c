/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpTextRow MpTextRow;
struct MpTextRow {
    char _p0[0x14];
    s32 label_element;
    char _p18[0x44];
    s32 value_element;
};

s32 func_0069D318(s32, void *);

/* Sets the label and value element texts from the row's buffers. */
void mp_text_row_refresh_texts(MpTextRow *row) {
    s32 temp_a0;
    s32 temp_a0_2;

    temp_a0 = row->label_element;
    if (temp_a0 != 0) {
        func_0069D318(temp_a0, (char *)row + 0x18);
    }
    temp_a0_2 = row->value_element;
    if (temp_a0_2 != 0) {
        func_0069D318(temp_a0_2, (char *)row + 0x60);
    }
}
