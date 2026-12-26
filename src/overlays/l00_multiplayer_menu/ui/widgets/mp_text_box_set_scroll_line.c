/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpTextBox MpTextBox;
struct MpTextBox {
    char _p0[0xB6C];
    s32 line_count;
    s32 scroll_line;
};

/* Sets the first shown line when it is within 0 and the line count. */
void mp_text_box_set_scroll_line(MpTextBox *box, s32 line) {
    if ((line >= 0) && (box->line_count >= line)) {
        box->scroll_line = line;
    }
}
