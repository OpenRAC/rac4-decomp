#include "common.h"
#include "names/level_00.h"

extern u8 mp_label_vtable[];
s32 func_L00_007107C0();

/* Restores the label vtable and runs the base widget destructor. */
s64 func_L00_00710D08(char * label) {
    *(s32 *)(label+88) = (s32)mp_label_vtable;
    return func_L00_007107C0(label);
}
