/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

extern u8 D_00269FC0[];

/* Clears the words at +0x100 and +0x104 of the two 0x110-byte records at D_00269FC0. */
void func_L01_0058A070(void)
{
    u8 *record = D_00269FC0;

    do {
        *(s32 *)(record + 0x104) = 0;
        *(s32 *)(record + 0x100) = 0;
        record += 0x110;
    } while ((s32)record < (s32)(D_00269FC0 + 0x220));
}
