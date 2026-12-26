/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

s64 hover_drone_is_destroyed(int arg0);

/* Returns 1 when the pvars byte at +0x458 is 0 and `hover_drone_is_destroyed` holds (mode 10, state 37),
   else 0. */
s32 hover_drone_is_gone(void *arg0) {
    u8 var_3;
    u32 var_2;
    s32 var_5;

    var_2 = *(u32 *)((u8 *)arg0 + 0xAC);
    var_3 = *(u8 *)((u8 *)var_2 + 0x458);
    var_5 = 0;
    if (var_3 == 0) {
        var_2 = (u32) (hover_drone_is_destroyed((s32) arg0) != 0);
        var_5 = (s32) var_2;
    }
    return var_5;
}