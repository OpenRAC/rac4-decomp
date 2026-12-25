#include "common.h"

extern s32 func_00502738(s32 arg0, s32 arg1);
extern s32 func_00502448(s32 *arg0);

/* Opens the layout and returns the address of screen arg1 from its offset table; an index out of
   range returns the position after the count. */
s32 func_005028C0(s32 layout, u32 index, s32 header_flags) {
    s32 entry;
    s32 count;

    entry = func_00502738(layout, header_flags);
    if (entry != 0) {
        count = func_00502448(entry);
        entry += 4;
        if (index < count) {
            entry = layout + func_00502448(entry + (index << 2));
        }
    }
    return entry;
}
