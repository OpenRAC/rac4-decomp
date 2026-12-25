#include "common.h"
#include "names/level_00.h"

extern u8 mp_toggle_row_vtable[];
s32 func_L00_007107C0();

/* Restores the toggle row vtable and runs the base widget destructor. */
s64 func_L00_007110F8(char * row) {
    *(s32 *)(row+88) = (s32)mp_toggle_row_vtable;
    return func_L00_007107C0(row);
}
