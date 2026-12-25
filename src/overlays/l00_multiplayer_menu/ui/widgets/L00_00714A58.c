#include "common.h"
#include "names/level_00.h"

extern u8 mp_slider_vtable[];
s32 func_L00_007107C0();

/* Restores the slider vtable and runs the base widget destructor. */
s64 func_L00_00714A58(char * slider) {
    *(s32 *)(slider+88) = (s32)mp_slider_vtable;
    return func_L00_007107C0(slider);
}
