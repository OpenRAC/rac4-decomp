#include "common.h"



void func_00591BD8(u8 *, s32, s32);
void func_L01_0056E7F8(void *);
void func_L01_005A8928(s32);


/* Calls func_L01_0056E7F8 and func_L01_005A8928 on the moby, then sets state 11. */
void func_L01_004C3E10(s32 moby) {
    func_L01_0056E7F8((void *)moby);
    func_L01_005A8928(moby);
    func_00591BD8((u8 *)moby, 0xB, -1);
}
