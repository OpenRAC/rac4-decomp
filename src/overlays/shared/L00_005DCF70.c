#include "common.h"

extern s32 D_00222450;
extern u8 *D_0022246C;
extern u8 *D_00222470;
extern u32 D_0021DDB8;

// Count the 0x100-byte records that are free or expired, and all those after the first 0xFF one.
void func_L00_005DCF70(void) {
    u8 *p;
    s32 found = 0;

    D_00222450 = 0;
    for (p = D_0022246C; p < D_00222470; p += 0x100) {
        if ((p[0x20] >= 0xFE && D_0021DDB8 >= *(u32 *)(p + 0xA0)) || found) {
            D_00222450++;
            if (p[0x20] == 0xFF) {
                found = 1;
            }
        }
    }
}
