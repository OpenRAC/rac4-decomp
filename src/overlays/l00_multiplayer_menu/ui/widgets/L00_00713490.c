#include "common.h"
#include "names/level_00.h"

extern u8 mp_list_box_vtable[];
s32 func_L00_007107C0();

/* Restores the list box vtable and runs the base widget destructor. */
s64 func_L00_00713490(char * list) {
    *(s32 *)(list+88) = (s32)mp_list_box_vtable;
    return func_L00_007107C0(list);
}
