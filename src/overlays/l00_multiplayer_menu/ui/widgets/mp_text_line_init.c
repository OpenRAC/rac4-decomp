#include "common.h"
#include "names/levels.h"

// Call `mp_widget_init`, then copy +0x40 of arg1 to +0x5C.

typedef struct MpTextLineDesc {
    char _p0[0x40];
    s32 text;
} MpTextLineDesc;

typedef struct MpTextLine {
    char _p0[0x5C];
    s32 text;
} MpTextLine;

extern void mp_widget_init(MpTextLine *arg0, MpTextLineDesc *arg1);

/* Initializes the base widget and copies the text pointer word from the descriptor. */
void mp_text_line_init(MpTextLine *line, MpTextLineDesc *desc) {
    mp_widget_init(line, desc);
    line->text = desc->text;
}
