#include "common.h"
#include "names/level_00.h"

extern u8 mp_choice_row_vtable[];
s32 func_L00_00710750();
s32 func_L00_00711690();

/* Constructs a base widget, switches it to the choice row vtable and initializes it; returns the
   row. */
s64 func_L00_00711618(char *row, s32 desc) {
    func_L00_00710750(row);
    *(s32 *)(row + 88) = (s32)mp_choice_row_vtable;
    func_L00_00711690(row, desc);
    return (s32)row;
}
