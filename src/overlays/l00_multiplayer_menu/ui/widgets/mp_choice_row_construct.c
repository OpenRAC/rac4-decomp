#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_choice_row_vtable[];
s32 mp_widget_construct_base();
s32 mp_choice_row_init();

/* Constructs a base widget, switches it to the choice row vtable and initializes it; returns the
   row. */
s64 mp_choice_row_construct(char *row, s32 desc) {
    mp_widget_construct_base(row);
    *(s32 *)(row + 88) = (s32)mp_choice_row_vtable;
    mp_choice_row_init(row, desc);
    return (s32)row;
}
