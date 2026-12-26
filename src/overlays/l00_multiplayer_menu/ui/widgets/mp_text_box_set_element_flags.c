#include "common.h"
#include "names/levels.h"

typedef struct MpTextBox {
    u8 pad0[0x68];
    s32 visible_line_count;
    void *line_elements[1];
} MpTextBox;

extern s32 func_0069CC48(void *arg0, s32 arg1, s32 arg2);
extern void mp_text_box_wrap_lines(void *arg0);

/* Sets the flags on every line element and rewraps the text if any accepted them; returns
   whether any did. */
s32 mp_text_box_set_element_flags(MpTextBox *box, s32 flags, s32 value) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < box->visible_line_count; i++) {
        result |= func_0069CC48(box->line_elements[i], flags, value) != 0;
    }
    if (result == 1) {
        mp_text_box_wrap_lines(box);
    }
    return result;
}
