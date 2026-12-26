#include "common.h"
#include "names/game.h"

extern void *moby_get_class_table(s32);

// Call the function whose address is the first word of the pointer returned by `moby_get_class_table` with arg0; return 0 when arg0 is 0.
s32 mp_player_from_moby(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return ((s32 (*)(s32))(*(u32 *)moby_get_class_table(arg0)))(arg0);
}
