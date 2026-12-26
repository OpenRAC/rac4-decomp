/* cflags:  */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L01_004C45B0(void *);
extern s32 challenge_check_result(void *);
extern s32 func_L01_0058A000(void *);
extern s32 func_00474368(void *, s32, s32);

/* Unless func_L01_0058A000 takes the moby out, sets it up in state 0 and moves it from state 1
   to 2 once `challenge_check_result` passes. */
void func_L05_004F0FD8(u8 *moby) {
    if (func_L01_0058A000(moby) == 0) {
        if (moby[0x20] == 0) {
            func_L01_004C45B0(moby);
        }
        if (moby[0x20] == 1 && challenge_check_result(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
    }
}
