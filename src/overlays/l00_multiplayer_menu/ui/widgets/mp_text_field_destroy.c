#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_field_vtable[];
s32 mp_widget_destroy();

/* Restores the text field vtable and runs the base widget destructor. */
s64 mp_text_field_destroy(char * field) {
    *(s32 *)(field+88) = (s32)mp_text_field_vtable;
    return mp_widget_destroy(field);
}
