#include "common.h"
#include "names/level_00.h"

extern u8 mp_spinner_vtable[];
s32 func_L00_007107C0();

/* Restores the spinner vtable and runs the base widget destructor. */
s64 func_L00_007143D8(char * spinner) {
    *(s32 *)(spinner+88) = (s32)mp_spinner_vtable;
    return func_L00_007107C0(spinner);
}
