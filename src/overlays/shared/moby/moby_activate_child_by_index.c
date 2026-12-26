#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern u8 *moby_list_short;
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

// Switch an object to state 3 unless it is already there; return whether it changed.
s32 moby_activate_child_by_index(u8 *arg0, s32 arg1) {
    s32 state = 3;
    s32 *list = (s32 *)(*(u8 **)(arg0 + 0xAC) + 0x10);
    u8 *obj = moby_list_short + (list[arg1] << 8);

    if (obj[0x20] != state) {
        moby_set_state_level(obj, state, -1);
        return 1;
    }
    return 0;
}
