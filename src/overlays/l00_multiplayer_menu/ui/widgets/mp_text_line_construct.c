#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_line_vtable[];
s32 mp_widget_construct_base();
void mp_text_line_init();

/* Constructs a base widget, switches it to the text line vtable and initializes it; returns the
   line. */
s64 mp_text_line_construct(char *line, s32 desc) {
    mp_widget_construct_base(line);
    *(s32 *)(line + 88) = (s32)mp_text_line_vtable;
    mp_text_line_init(line, desc);
    return (s32)line;
}
