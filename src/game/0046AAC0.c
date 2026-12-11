#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f8;
    u8 f9;
    u8 padA[0x2];
} Type1;

typedef struct {
    Type1 f0[0x40];
    u8 f300;
    u8 pad301[0x3];
} Type2;

extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 D_1F87F0[];

/* Checks whether entry arg1 for slot arg0 is eligible based on flags and state. */
s32 func_0046AAC0(s32 arg0, s32 arg1)
{
    Type1 *entry;
    s32 f8;
    s32 i;

    entry = (Type1 *)(arg1 * 0xC + (arg0 - 1) % 0x14 * 0x304 + (s32)D_1F87F0);
    f8 = entry->f8;
    if (!(f8 & 1)) {
        return 0;
    }
    if (arg0 == 1 || arg0 == 0x15) {
        if (arg1 >= 8) {
            return 0;
        }
        if (!((f8 >> 1) & 1) && arg1 != 0) {
            return 0;
        }
        if (*(s32 *)((u8 *)func_0054A998(func_0054AB08(arg0, arg1)) + 0x14) != 0) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            s32 f8_i = ((Type1 *)((arg0 - 1) % 0x14 * 0x304 + i * 0xC + (s32)D_1F87F0))->f8;
            if (((f8_i >> 1) & 1) &&
                *(s32 *)((u8 *)func_0054A998(func_0054AB08(arg0, i)) + 0x14) == 0 &&
                i > arg1) {
                return 0;
            }
        }
        return 1;
    } else {
        s32 f300 = ((Type2 *)((arg0 - 1) % 0x14 * 0x304 + (s32)D_1F87F0))->f300;
        if ((f300 >> 3) & 1) {
            return 1;
        }
        if (*(s32 *)((u8 *)func_0054A998(func_0054AB08(arg0, arg1)) + 0x14) != 0) {
            return 1;
        }
        if (entry->f9 != 0) {
            return 0;
        }
        return 1;
    }
}
