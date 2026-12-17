/* cflags: */
/* Same code as func_L05_004C00B8 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"

extern void func_L01_00513E78(u8 *arg0);
extern u8 D_L05_003A6CF0[];
s32 D_00221F28 = (s32)D_L05_003A6CF0;
s32 D_00221F2C = 0x7F804020;
s32 D_00221F30 = 0x00804020;
s32 D_00221F38[2] = {0x3F000000, 0x3F000000};
s32 D_00221F40[2] = {0x40A00000, 0x40A00000};
s32 D_00221F48[2] = {0x40400000, 0x40400000};

/* First call: marks the object started and fills its state block from the globals, then runs func_L01_00513E78. */
void func_L05_004C01A8(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        *(u8 *)(arg0 + 0x20) = 1;
        *(s32 *)(s + 0x14) = (s32)D_00221F38;
        *(s32 *)(s + 0x10) = (s32)D_00221F40;
        *(s32 *)(s + 0xC) = 2;
        *(s32 *)(s + 4) = D_00221F28;
        *(s32 *)(s + 0x18) = D_00221F2C;
        *(s32 *)(s + 0x1C) = D_00221F30;
        *(s32 *)(s + 8) = (s32)D_00221F48;
        *(s32 *)s = 0;
        *(s32 *)(s + 0x20) = D_00221F2C;
    }
    func_L01_00513E78(arg0);
}
