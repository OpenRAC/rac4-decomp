/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "l00_menu_methods.h"

/* Removes an entry by shifting later records down one slot. */
s32 func_L00_0053A4D8(s32 index)
{
    if (index < D_004A3054[0]) {
        s32 cursor = index;
        s32 next = cursor + 1;
        for (; next < D_004A3054[0]; ++next) {
            L00MenuMethodEntry *destination = &D_00476F88[cursor];
            L00MenuMethodEntry *source = &D_00476F88[cursor + 1];
            cursor = next;
            *destination = *source;
        }
        --D_004A3054[0];
        return 0;
    }
    return 1;
}
