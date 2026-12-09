/* cflags: -fno-schedule-insns */
#include "common.h"

extern s32 func_00505B20(void);
extern u8 D_003D9528[];
extern u8 D_30A490[];

/* Calls the function at +0x10 of the D_003D9528 entry for slot func_00505B20(), with mode 1 or -1 for arg0. */
void func_004BA820(s32 arg0) {
    s32 *entry;
    u8 *temp;
    u32 mode;

    entry = (s32 *)(D_30A490 + (func_00505B20() * 0x14));
    temp = D_003D9528;
    mode = 1;
    if (arg0 != 0) {
        mode = 0xFFFFFFFF;
    }
    temp -= -(entry[1] * 0x14);
    ((void (*)(u32, u8 *, s32, s32))(*(u32 *)(temp + 0x10)))(mode, temp, 1, 0x14);
}
