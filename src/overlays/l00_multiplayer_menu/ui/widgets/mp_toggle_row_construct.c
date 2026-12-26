#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_toggle_row_vtable[];
s32 mp_widget_construct_base();
void mp_toggle_row_init();

/* Constructs a base widget, switches it to the toggle row vtable and initializes it; returns the
   row. */
s64 mp_toggle_row_construct(char *row, s32 desc) {
    mp_widget_construct_base(row);
    *(s32 *)(row + 88) = (s32)mp_toggle_row_vtable;
    mp_toggle_row_init(row, desc);
    return (s32)row;
}
