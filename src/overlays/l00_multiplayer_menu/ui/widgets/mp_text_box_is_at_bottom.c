/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpTextBox MpTextBox;
struct MpTextBox {
    char _p0[0x68];
    s32 visible_line_count;
    char _p6C[0xB00];
    s32 line_count;
    s32 scroll_line;
};

/* Returns whether the shown lines reach the end of the text. */
s32 mp_text_box_is_at_bottom(MpTextBox *box) {
    return (box->scroll_line + box->visible_line_count) >= box->line_count;
}
