#include "common.h"
#include "names/level_01.h"
extern void func_004E6440(void *);
extern void func_L00_005B0038(void *, void *, void *);
extern void func_L01_004E5E50(void *);
extern void func_L01_00591BD8(void *, s32, s32);
extern void func_L01_004E6080(void *);
extern s32 draw_callbacks;

/* Per-frame update: in state 0 initializes and enters state 1; in state 1 runs its logic and
   queues its draw callback. */
void func_L01_004E5DD0(void *moby) {
    switch (*((u8 *)moby + 0x20)) {
    case 0:
        func_004E6440(moby);
        func_L01_00591BD8(moby, 1, -1);
        break;
    case 1:
        func_L01_004E5E50(moby);
        func_L00_005B0038(&draw_callbacks, func_L01_004E6080, moby);
        break;
    }
}
