#include "common.h"
#include "names/levels.h"

extern void *moby_get_mission_vars(void);
extern u8 remaining_counter_count_live(void *arg0);

/* Returns whether the value at 0x75 of the linked object is zero, or the 004E4358 result when the flag at 0x10 is set */
s32 challenge_counter_is_complete(u8 *arg0) {
    u8 value;

    if (((u8 *)moby_get_mission_vars())[0x10] != 0) {
        return remaining_counter_count_live(arg0) == 0;
    }
    value = (*(u8 **)(arg0 + 0xAC))[0x75];
    return value == 0;
}
