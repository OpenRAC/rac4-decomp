/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_005A02D0(s32);

/* Calls func_005A02D0 on the member at +0x150 and returns the object itself; probably a
   constructor. */
s32 func_L00_005A02D8(s32 object) {
    func_005A02D0(object + 0x150);
    return object;
}
