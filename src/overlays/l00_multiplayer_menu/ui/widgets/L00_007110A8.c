#include "common.h"
#include "names/level_00.h"

extern u8 mp_toggle_row_vtable[];
s32 func_L00_00710750();
void func_L00_00711120();

/* Constructs a base widget, switches it to the toggle row vtable and initializes it; returns the
   row. */
s64 func_L00_007110A8(char *row, s32 desc) {
    func_L00_00710750(row);
    *(s32 *)(row + 88) = (s32)mp_toggle_row_vtable;
    func_L00_00711120(row, desc);
    return (s32)row;
}
