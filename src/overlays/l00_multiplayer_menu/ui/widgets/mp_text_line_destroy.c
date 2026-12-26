#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_line_vtable[];
s32 mp_widget_destroy();

/* Restores the text line vtable and runs the base widget destructor. */
s64 mp_text_line_destroy(char * line) {
    *(s32 *)(line+88) = (s32)mp_text_line_vtable;
    return mp_widget_destroy(line);
}
