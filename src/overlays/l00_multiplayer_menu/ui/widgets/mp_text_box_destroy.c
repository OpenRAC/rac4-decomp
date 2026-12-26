#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_box_vtable[];
s32 mp_widget_destroy();

/* Restores the text box vtable and runs the base widget destructor. */
s64 mp_text_box_destroy(char * box) {
    *(s32 *)(box+88) = (s32)mp_text_box_vtable;
    return mp_widget_destroy(box);
}
