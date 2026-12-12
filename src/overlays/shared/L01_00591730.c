#include "common.h"

extern s32 func_L00_005C88C0(s32);
extern u8 D_171B40[];

// When the check passes, count a step and raise the level once enough steps have built up.
void func_L01_00591730(s32 arg0) {
    if (func_L00_005C88C0(arg0) != 0) {
        if (D_171B40[0x1E] + 1 < 20) {
            D_171B40[0x1F]++;
            if (D_171B40[0x1F] >= (D_171B40[0x1E] + 1) >> 1) {
                D_171B40[0x1E]++;
                D_171B40[0x1F] = 0;
            }
        }
    }
}
