#include "common.h"

extern s32 D_00222B20;
void func_L01_00550700(s32, s32, s32, s32, s32, s32);

/* Calls func_L01_00550700 with D_00222B20 as its first argument. */
void func_L01_0055AC18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_L01_00550700((s32)&D_00222B20, arg0, arg1, arg2, arg3, arg4);
}
