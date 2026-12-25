#include "common.h"

void func_00474368(void *object, s32 state, s32 animation);

s32 func_L01_004B5878(void *);

/* Unless the trooper is in mode 6, starts a route state when func_L01_004B5878 allows it: state
   12 if flag 4 of vars+0x3D0 is set, else state 14 if flag 1 is set. */
void func_L01_004B48F8(void *moby) {
    s32 flags;
    void *vars;

    vars = *(void **)((u8 *)moby + 0xAC);
    if ((*(u8 *)((s8 *)(moby) + (0x69))) != 6) {
        flags = (*(s32 *)((s8 *)(vars) + (0x3D0)));
        if (flags & 4) {
            if (func_L01_004B5878(moby) != 0) {
                func_00474368(moby, 0xC, 6);
            }
        } else if ((flags & 1) && (func_L01_004B5878(moby) != 0)) {
            func_00474368(moby, 0xE, 6);
        }
    }
}
