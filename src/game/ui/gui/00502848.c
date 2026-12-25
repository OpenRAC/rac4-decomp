#include "common.h"

extern s32 func_00502440(s32 *arg0);
extern s32 func_00502448(s32 *arg0);
extern s32 func_005027E0(s32 arg0);

/* Returns the address of entry index of the offset table found by func_005027E0 in the layout
   data, or 0 when out of range. */
s32 func_00502848(s32 layout, s32 index) {
    s32 entry;
    s32 count;

    entry = func_005027E0(layout);
    if (entry != 0) {
        count = func_00502440((s32 *)entry);
        entry += 4;
        if (index < count && index >= 0) {
            entry = func_00502448((s32 *)(entry + (index << 2))) + layout;
        } else {
            entry = 0;
        }
    }
    return entry;
}
