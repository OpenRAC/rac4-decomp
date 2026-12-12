#include "common.h"

extern s32 func_L01_00513E78();
s32 D_00221ED8 = 0;
s32 D_00221EDC = 0;
s32 D_00221EE0 = 0;
s32 D_00221EE8[2] = { 0, 0 };
s32 D_00221EF0[2] = { 0, 0 };
s32 D_00221EF8[2] = { 0, 0 };

// On first call, mark the object initialised and fill its state block, then run the common update.
void func_L05_004C00B8(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(s32 **)(p + 0x14) = D_00221EE8;
        *(s32 **)(p + 0x10) = D_00221EF0;
        *(s32 *)(p + 0xC) = 2;
        *(s32 *)(p + 0x4) = D_00221ED8;
        *(s32 *)(p + 0x18) = D_00221EDC;
        *(s32 *)(p + 0x1C) = D_00221EE0;
        *(s32 **)(p + 0x8) = D_00221EF8;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = D_00221EDC;
    }
    func_L01_00513E78(arg0);
}
