/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005E7538(void *, s32, f32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Does nothing outside state 0. Otherwise goes to state 4 with a random value from 0 to 24
   applied when both entries of the first or of the second pair of private data are -1, else to
   state 1. Returns 1 when it changed state. */
s32 group_trigger_sequence_start(u8 *moby) {
    s32 temp_a0;
    s32 *temp_v1;

    temp_v1 = *(s32 **)(moby + 0xAC);
    if (*(u8 *)(moby + 0x20) != 0) {
        return 0;
    }
    if ((temp_v1[0] != -1) || (temp_v1[1] != -1)) {
        temp_a0 = temp_v1[2];
        if (temp_a0 != -1) {
            goto state1;
        }
        if (temp_v1[3] != temp_a0) {
            goto state1;
        }
    }
    func_L00_005E7538(moby, 0, (f32) func_L00_005E60D0(0, 0x19));
    moby_set_state_level(moby, 4, -1);
    return 1;
state1:
    moby_set_state_level(moby, 1, -1);
    return 1;
}
