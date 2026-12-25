#include "common.h"

/* Calls the three-parameter update routine with the global object at 0x0022B20
   and the argument's +0x10 / +0xF0 offsets, passing three zero arguments. */
extern s32 func_L01_00550790(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 D_00222B20;

/* Passes the moby, its position and its rotation to a shared routine with a global table, with
   the other arguments zero. */
void func_L01_004C8070(s32 moby) {
    func_L01_00550790((s32)&D_00222B20, moby, moby + 0x10, moby + 0xF0, 0, 0, 0);
}
