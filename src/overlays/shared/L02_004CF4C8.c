#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* In state 0, sets the update distance to 0xFF, clears the pvars word at +4, raises the word at
   +0 to 1 if it is not positive, and enters state 1. */
void func_L02_004CF4C8(u8 *moby) {
    s32 value;
    u8 state;
    u8 *pvars;

    state = moby[0x20];
    pvars = *(u8 **)(moby + 0xAC);
    if (state == 0) {
        moby[0x30] = 0xFF;
        *(s32 *)(pvars + 4) = 0;
        value = *(s32 *)pvars;
        if ((s32)state >= value) {
            value = 1;
        }
        *(s32 *)pvars = value;
        moby_set_state_level(moby, 1, -1);
    }
}
