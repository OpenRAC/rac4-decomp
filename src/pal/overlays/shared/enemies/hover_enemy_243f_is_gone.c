/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

s64 flying_enemy_is_destroyed(int arg0);

/* Returns 1 when the moby is destroyed (`flying_enemy_is_destroyed`) and the byte at 0x408 in its vars is
   clear, else 0. */
s32 hover_enemy_243f_is_gone(void *arg0) {
    u8 var_3;
    u32 var_2;
    s32 var_5;

    var_2 = *(u32 *)((u8 *)arg0 + 0xAC);
    var_3 = *(u8 *)((u8 *)var_2 + 1032);
    var_5 = 0;
    if (var_3 == 0) {
        var_2 = (u32) (flying_enemy_is_destroyed((s32) arg0) != 0);
        var_5 = (s32) var_2;
    }
    return var_5;
}