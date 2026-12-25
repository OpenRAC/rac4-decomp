#include "common.h"
#include "names/level_00.h"

extern u8 mp_text_field_vtable[];
s32 func_L00_007107C0();

/* Restores the text field vtable and runs the base widget destructor. */
s64 func_L00_00716888(char * field) {
    *(s32 *)(field+88) = (s32)mp_text_field_vtable;
    return func_L00_007107C0(field);
}
