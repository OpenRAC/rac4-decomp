#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void moby_set_state_level(void *, s32, s32);
extern s32 hero_pointers[];

// In state 0 only: for each of the ten `hero_pointers` flags that is set, clear the
// matching word of the linked object (from +0x6C), then move to state 1 (-1).
// Returns 1 when it ran.
s32 func_L01_004AE510(void *object) {
    s32 *flag_ptr;
    s32 *slot;
    s32 flag;
    s32 remaining;
    s32 result;
    if (*((u8 *)object + 0x20) != 0) return 0;
    {
        flag = hero_pointers[0];
        remaining = 9;
        flag_ptr = &hero_pointers[0];
        slot = *(s32 **)((u8 *)object + 0xAC) + 0x1B;
        do {
            if (flag != 0) *slot = 0;
            flag_ptr += 1;
            slot += 1;
            remaining -= 1;
            flag = *flag_ptr;
        } while (remaining >= 0);
        moby_set_state_level(object, 1, -1);
        result = 1;
    }
    return result;
}
