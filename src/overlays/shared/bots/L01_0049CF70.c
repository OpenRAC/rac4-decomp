/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L01_0049CFB8();
s32 func_L01_0049DE60(s32);
s32 func_L01_0049E420(s32);
s32 func_L01_004A2570(s32);

/* Runs one frame of a squad bot when a shared check passes: its order, its state and a third
   update step. */
void func_L01_0049CF70(s32 moby) {
    if (func_L01_0049CFB8() != 0) {
        func_L01_0049DE60(moby);
        func_L01_0049E420(moby);
        func_L01_004A2570(moby);
    }
}
