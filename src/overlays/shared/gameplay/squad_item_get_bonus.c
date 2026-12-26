#include "common.h"
#include "names/levels.h"

extern void *func_L00_005F2FB8(void);

/* Returns the bonus for upgrade index: 0 if it is not owned, else a level multiplier from 1 to 8
   scaled by 1, 3, 5 or 10 depending on the index. */
f32 squad_item_get_bonus(s32 index) {
    f32 level;
    u8 *flags;

    flags = func_L00_005F2FB8();
    if ((flags + index)[0x1F4] == 0) {
        return 0.0f;
    }
    level = 1.0f;
    if (flags[0x204] != 0) {
        level = 8.0f;
    } else if (flags[0x203] != 0) {
        level = 7.0f;
    } else if (flags[0x202] != 0) {
        level = 6.0f;
    } else if (flags[0x201] != 0) {
        level = 5.0f;
    } else if (flags[0x200] != 0) {
        level = 4.0f;
    } else if (flags[0x1FF] != 0) {
        level = 3.0f;
    } else if (flags[0x1FE] != 0) {
        level = 2.0f;
    }
    if (index == 1) {
        return level;
    }
    if (index == 3) {
        return level * 3.0f;
    }
    if (index == 2) {
        return level * 5.0f;
    }
    if (index == 4) {
        return level * 5.0f;
    }
    if (index == 5) {
        return level * 10.0f;
    }
    return 0.0f;
}
