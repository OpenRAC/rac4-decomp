#include "common.h"
#include "names/game.h"

/* Sets or clears the mask bits in a group's flag byte at +0x1EC. */
void gui_group_set_flag_bits(void *group, u32 mask, s32 enable)
{
    u8 *flag = (u8 *)group + 0x1EC;
    if (enable) {
        *flag |= mask;
    } else {
        *flag &= ~mask;
    }
}
