#include "common.h"
#include "names/levels.h"

extern s32 func_L01_004D9120(void *);
extern s32 challenge_check_result(void *);
extern s32 func_L01_00585D40();
extern s32 moby_set_state_level(void *, s32, s32);

/* Update of a moby that, unless func_L01_00585D40 says to skip it, initializes itself in state 0
   and moves to state 2 once `challenge_check_result` reports true in state 1. */
void func_L01_004D90B0(u8 *moby) {
    if (func_L01_00585D40() == 0) {
        if (moby[0x20] == 0) {
            func_L01_004D9120(moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            moby_set_state_level(moby, 2, -1);
        }
    }
}
