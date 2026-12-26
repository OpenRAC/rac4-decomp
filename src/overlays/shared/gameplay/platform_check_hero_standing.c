#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 *hero_pointers[];

// In state 1, if a slot targets this object with a count of 3 or more, switch the object to state 5.
s32 platform_check_hero_standing(u8 *obj) {
    s32 i;
    u8 *p;

    if (obj[0x20] != 1) {
        return 1;
    }
    for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
        if (p != 0 && *(u8 **)(p + 0x2EC) == obj && *(s32 *)(p + 0x2F0) >= 3) {
            moby_set_state_level(obj, 5, -1);
            return 1;
        }
    }
    return 0;
}
