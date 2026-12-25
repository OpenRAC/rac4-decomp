#include "common.h"
#include "names/level_00.h"

extern u8 mp_text_box_vtable[];
s32 func_L00_007107C0();

/* Restores the text box vtable and runs the base widget destructor. */
s64 func_L00_00715760(char * box) {
    *(s32 *)(box+88) = (s32)mp_text_box_vtable;
    return func_L00_007107C0(box);
}
