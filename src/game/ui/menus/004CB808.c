#include "common.h"

void func_00497980(s32 a0);

s32 func_004CD5F0();
extern s32 D_30EAA0_[];
#define D_30EAA0 (D_30EAA0_[0])

/* Puts the item select screen of one player into state 2, calls func_00497980 with 6 and
   func_004CD5F0. */
void func_004CB808(s32 player) {
    *((s32 *)((u32)&D_30EAA0 + (player * 0x64))) = 2;
    func_00497980(6);
    func_004CD5F0();
}
