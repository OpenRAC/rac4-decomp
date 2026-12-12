/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 func_00633A10(s32);

extern s32 D_0021E6B8;
extern s32 D_0021E6D4[];
extern u8 *D_0021E6D8;

// Pick the two slots of the linked state (swapped when the first is already slot 0) and cache their entries.
void func_L15_004DD590(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    if (D_0021E6D4[0] == 0 && (s32)D_0021E6D8 == 1) {
        if (*(s32 *)(vars + 0x280) == func_00633A10(0)) {
            *(s32 *)(vars + 0x280) = func_00633A10(1);
            *(s32 *)(vars + 0x284) = func_00633A10(0);
        } else {
            *(s32 *)(vars + 0x280) = func_00633A10(0);
            *(s32 *)(vars + 0x284) = func_00633A10(1);
        }
        *(s32 *)(vars + 0x1C4) = *(s32 *)(*(s32 *)(vars + 0x280) + 0x2EF0);
        *(s32 *)(vars + 0x1C8) = *(s32 *)(*(s32 *)(vars + 0x284) + 0x2EF0);
    } else {
        *(s32 *)(vars + 0x280) = func_00633A10(0);
        *(s32 *)(vars + 0x284) = 0;
        *(s32 *)(vars + 0x1C4) = *(s32 *)(D_0021E6B8 + 0x2EF0);
        *(s32 *)(vars + 0x1C8) = 0;
    }
}
