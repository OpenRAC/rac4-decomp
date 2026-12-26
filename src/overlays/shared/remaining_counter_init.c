#include "common.h"
#include "names/levels.h"

s32 remaining_counter_count_live(void *object);
void func_00585D88(void *object);
void moby_set_state_level(void *object, s32 state, s32 arg);

/* Initializes a moby: stores the value of `remaining_counter_count_live` in two pvar bytes, then enters state
   1. */
void remaining_counter_init(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 value;

    value = remaining_counter_count_live(moby);

    vars[0x76] = value;
    vars[0x75] = value;

    func_00585D88(moby);
    moby_set_state_level(moby, 1, -1);
}
