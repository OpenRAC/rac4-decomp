/* cflags: -G0 -mno-split-addresses */
/* C from the PAL source src/pal/game/0044D7F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_00221370;
extern s32 D_00221374;
extern s32 D_00221378;
extern void func_0044D960(void *, s32, s32, s32);

void func_0044D150(u8 *arg0)
{
    func_0044D960(&D_00221370, 0xE, 1, 2);
    D_00221370 = 0;
    D_00221374 = 0;
    D_00221378 = 0;
    *arg0 = 0;
}
