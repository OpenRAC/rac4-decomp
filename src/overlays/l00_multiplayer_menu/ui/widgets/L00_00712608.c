#include "common.h"
#include "names/level_00.h"

extern u8 mp_menu_vtable[];
s32 func_L00_007107C0();

/* Restores the menu vtable and runs the base widget destructor. */
s64 func_L00_00712608(char * menu) {
    *(s32 *)(menu+88) = (s32)mp_menu_vtable;
    return func_L00_007107C0(menu);
}
