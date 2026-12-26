/* cflags:  */
/* Follow the matched US sibling L05_004EDC00 and PAL L05_004EF810/L05_004F0FD8 at OpenRAC 3181de05; the second local callee differs. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void trooper_restart(s32);
extern s32 challenge_check_result(void *);
extern s32 mission_moby_take_out_if_marked(void *);
extern s32 moby_set_state(void *, s32, s32);

/* Unless `mission_moby_take_out_if_marked` takes the moby out, sets it up in state 0 and moves it from state 1
   to 2 once `challenge_check_result` passes. */
void func_L05_004EF380(u8 *moby) {
    if (mission_moby_take_out_if_marked(moby) == 0) {
        if (moby[0x20] == 0) {
            trooper_restart((s32)moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
}
