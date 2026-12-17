/* cflags: -G0 -mno-split-addresses */
/* C from the PAL source src/pal/game/0044D7F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_00221270;
extern s32 D_00221274;
extern s32 D_00221278;
extern void func_0044D2B8(void *, s32, s32, s32);

void func_0044D150(u8 *arg0)
{
    func_0044D2B8(&D_00221270, 0xE, 1, 2);
    D_00221270 = 0;
    D_00221274 = 0;
    D_00221278 = 0;
    *arg0 = 0;
}
