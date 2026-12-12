#include "common.h"

extern s32 func_L01_00513E78();
extern u8 D_0039D730[];
extern u8 D_0039D748[];
extern u8 D_0039D760[];
s32 D_00220EF8 = 0;
s32 D_00220EFC = 0;
s32 D_00220F00 = 0;

// On first call, mark the object initialised and fill its state block, then run the common update.
void func_L02_00405428(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(u8 **)(p + 0x14) = D_0039D730;
        *(u8 **)(p + 0x10) = D_0039D748;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x4) = D_00220EF8;
        *(s32 *)(p + 0x18) = D_00220EFC;
        *(s32 *)(p + 0x1C) = D_00220F00;
        *(u8 **)(p + 0x8) = D_0039D760;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = D_00220EFC;
    }
    func_L01_00513E78(arg0);
}
