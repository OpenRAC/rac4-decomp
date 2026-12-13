#include "common.h"

typedef union { u8 bytes[4]; s32 word; } PackedBytes;

extern void func_L01_00516098(u8 *);
extern u8 D_L05_003A6CD0[];
u8 *D_L05_00221FB0 = D_L05_003A6CD0;
u32 D_L05_00221FB4 = 0x7F804020;
PackedBytes D_L05_00221FB8 = { { 0x20, 0x40, 0x80, 0x00 } };
f32 D_L05_00221FC0[2] = { 0.5f, 0.5f };
f32 D_L05_00221FC8[2] = { 3.0f, 3.0f };
f32 D_L05_00221FD0[2] = { 2.0f, 2.0f };

// On first call, mark the object initialised and fill its state block, then run the common update.
void func_L05_004C1980(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(s32 **)(p + 0x14) = (s32 *)D_L05_00221FC0;
        *(s32 **)(p + 0x10) = (s32 *)D_L05_00221FC8;
        *(s32 *)(p + 0xC) = 2;
        *(s32 *)(p + 0x4) = (s32)D_L05_00221FB0;
        *(s32 *)(p + 0x18) = D_L05_00221FB4;
        *(s32 *)(p + 0x1C) = D_L05_00221FB8.word;
        *(s32 **)(p + 0x8) = (s32 *)D_L05_00221FD0;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = D_L05_00221FB4;
    }
    func_L01_00516098(arg0);
}
