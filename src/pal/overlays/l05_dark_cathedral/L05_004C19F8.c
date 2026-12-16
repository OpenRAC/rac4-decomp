#include "common.h"

typedef union { u8 bytes[4]; s32 word; } PackedBytes;

extern void func_L01_00516098(u8 *);
extern u8 D_L05_003A6CF0[];
u8 *D_L05_00221FD8 = D_L05_003A6CF0;
u32 D_L05_00221FDC = 0x7F804020;
PackedBytes D_L05_00221FE0 = { { 0x20, 0x40, 0x80, 0x00 } };
f32 D_L05_00221FE8[2] = { 0.5f, 0.5f };
f32 D_L05_00221FF0[2] = { 5.0f, 5.0f };
f32 D_L05_00221FF8[2] = { 3.0f, 3.0f };

// On first call, mark the object initialised and fill its state block, then run the common update.
void func_L05_004C19F8(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(s32 **)(p + 0x14) = (s32 *)D_L05_00221FE8;
        *(s32 **)(p + 0x10) = (s32 *)D_L05_00221FF0;
        *(s32 *)(p + 0xC) = 2;
        *(s32 *)(p + 0x4) = (s32)D_L05_00221FD8;
        *(s32 *)(p + 0x18) = D_L05_00221FDC;
        *(s32 *)(p + 0x1C) = D_L05_00221FE0.word;
        *(s32 **)(p + 0x8) = (s32 *)D_L05_00221FF8;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = D_L05_00221FDC;
    }
    func_L01_00516098(arg0);
}
