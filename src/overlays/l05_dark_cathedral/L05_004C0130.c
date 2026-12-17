/* cflags: */
/* Same code as func_L05_004C00B8 (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"

extern void func_L01_00513E78(u8 *arg0);
extern u8 D_L05_003A6CD0[];
s32 D_00221F00 = (s32)D_L05_003A6CD0;
s32 D_00221F04 = 0x7F804020;
s32 D_00221F08 = 0x00804020;
s32 D_00221F10[2] = {0x3F000000, 0x3F000000};
s32 D_00221F18[2] = {0x40400000, 0x40400000};
s32 D_00221F20[2] = {0x40000000, 0x40000000};

/* First call: marks the object started and fills its state block from the globals, then runs func_L01_00513E78. */
void func_L05_004C0130(u8 *arg0) {
    u8 *s = *(u8 **)(arg0 + 0xAC);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        *(u8 *)(arg0 + 0x20) = 1;
        *(s32 *)(s + 0x14) = (s32)D_00221F10;
        *(s32 *)(s + 0x10) = (s32)D_00221F18;
        *(s32 *)(s + 0xC) = 2;
        *(s32 *)(s + 4) = D_00221F00;
        *(s32 *)(s + 0x18) = D_00221F04;
        *(s32 *)(s + 0x1C) = D_00221F08;
        *(s32 *)(s + 8) = (s32)D_00221F20;
        *(s32 *)s = 0;
        *(s32 *)(s + 0x20) = D_00221F04;
    }
    func_L01_00513E78(arg0);
}
