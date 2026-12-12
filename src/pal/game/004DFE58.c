#include "vu0.h"

extern u8 *D_00221F20;
extern s32 D_0021DAB4;
extern u8 *D_00221DF4;
extern s32 D_0021DAB0;
extern s32 D_00221304;
extern u8 *D_00221DF0;

void func_004DFE58(void) {
    u8 *ptr0;
    s32 value1;
    int i;

    ptr0 = D_00221F20;
    value1 = D_0021DAB4;
    D_00221DF4 = ptr0;
    ptr0 += 16;
    D_0021DAB0 = value1;
    D_00221F20 = ptr0;
    D_00221304 = 0;
    for (i = 0; i < *(s16 *)(D_00221DF0 + 0xC); i++) {
        *(s64 *)(*(u8 **)(D_00221DF0 + 0x10) + i * 16) = 0;
    }
}
