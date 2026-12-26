#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_choice_row_vtable[];
s32 mp_widget_destroy();

/* Restores the choice row vtable and runs the base widget destructor. */
s64 mp_choice_row_destroy(char * row) {
    *(s32 *)(row+88) = (s32)mp_choice_row_vtable;
    return mp_widget_destroy(row);
}
