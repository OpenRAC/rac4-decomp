#include "common.h"
#include "names/levels.h"

// Clear +0xB78, +0xB7C and +0xF7C, then call `mp_text_box_wrap_lines`.

typedef struct MpTextBox {
    char _p0[0xB78];
    s32 source_text;
    u8 text;
    char _pB7D[0xF7C - 0xB7D];
    s32 text_length;
} MpTextBox;

extern void mp_text_box_wrap_lines(MpTextBox *arg0);

/* Drops the source pointer, empties the buffer and length and rewraps. */
void mp_text_box_clear_text(MpTextBox *box) {
    box->source_text = 0;
    box->text = 0;
    box->text_length = 0;
    mp_text_box_wrap_lines(box);
}
