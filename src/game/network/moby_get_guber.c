#include "common.h"
#include "names/game.h"

extern void *moby_get_class_table(s32);

/* Calls `moby_get_class_table` with arg0, then calls the function at +4 of its result with arg0; returns 0 for a null arg0. */
s32 moby_get_guber(s32 arg0) {
    s32 (*fn)(s32);

    if (arg0 == 0) {
        return 0;
    }
    fn = *(s32 (**)(s32))((u8 *)moby_get_class_table(arg0) + 4);
    return fn(arg0);
}
