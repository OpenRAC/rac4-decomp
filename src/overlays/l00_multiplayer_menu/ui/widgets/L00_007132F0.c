#include "common.h"
#include "names/level_00.h"

extern u8 mp_text_line_vtable[];
s32 func_L00_007107C0();

/* Restores the text line vtable and runs the base widget destructor. */
s64 func_L00_007132F0(char * line) {
    *(s32 *)(line+88) = (s32)mp_text_line_vtable;
    return func_L00_007107C0(line);
}
