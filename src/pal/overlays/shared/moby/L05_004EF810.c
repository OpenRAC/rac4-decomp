/* cflags:  */
#include "common.h"

extern s32 func_L01_004DB0A0(void *);
extern s32 func_L01_00589E70(void *);
extern s32 func_L01_0058A000(void *);
extern s32 func_00474368(void *, s32, s32);

/* Sets the moby up in state 0, and from state 1 moves to state 2 once func_L01_00589E70 reports
   true; does nothing while func_L01_0058A000 is true. */
void func_L05_004EF810(u8 *moby) {
    if (func_L01_0058A000(moby) == 0) {
        if (moby[0x20] == 0) {
            func_L01_004DB0A0(moby);
        }
        if (moby[0x20] == 1 && func_L01_00589E70(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
    }
}
