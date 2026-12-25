#include "common.h"
#include "names/levels.h"
/* Sets the always-active byte, and the active byte too when it is 1. */
void mp_list_box_set_always_active(u8 *list, s32 always_active)
{
    u8 *state = (u8 *)((u32)list + 0x10000);
    state[0xE79] = always_active;
    if (always_active == 1)
        state[0xE78] = always_active;
}
