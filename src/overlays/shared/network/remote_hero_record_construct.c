/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_005A02D0(s32);

/* Calls func_005A02D0 on the member at +0x150 and returns the object itself; probably a
   constructor. */
s32 remote_hero_record_construct(s32 object) {
    func_005A02D0(object + 0x150);
    return object;
}
