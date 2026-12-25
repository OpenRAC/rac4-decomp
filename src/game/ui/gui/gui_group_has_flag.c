#include "common.h"
#include "names/game.h"

/* Returns 1 when any of the mask bits is set in a group's flag byte at +0x1EC. */
s32 gui_group_has_flag(char *group, u32 mask) {
    return (*(u8 *)(group + 0x1EC) & mask) != 0;
}
