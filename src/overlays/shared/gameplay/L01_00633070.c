#include "common.h"

s32 func_L01_00633030(s32 arg0);
extern u8 D_0020FF20[];

/* Sets the byte for the given index in D_0020FF20 to 1; index 8 also sets bit 0 of flag entry
   0x10. */
void func_L01_00633070(s32 index) {
    D_0020FF20[index] = 1;
    if (index == 8) {
        func_L01_00633030(0x10);
    }
}
