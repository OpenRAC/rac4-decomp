#include "common.h"
#include "names/levels.h"
/* Sets the active byte unless the list is marked always active. */
void mp_list_box_set_active(u8 *list, s32 active)
{
    u8 *state = (u8 *)((u32)list + 0x10000);
    if (!state[0xE79])
        state[0xE78] = active;
}
