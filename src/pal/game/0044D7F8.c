/* cflags: -G0 -mno-split-addresses */
#include "common.h"

extern s32 D_00221370;
extern s32 D_00221374;
extern s32 D_00221378;
extern void func_0044D960(void *, s32, s32, s32);

void func_0044D7F8(u8 *arg0)
{
    func_0044D960(&D_00221370, 0xE, 1, 2);
    D_00221370 = 0;
    D_00221374 = 0;
    D_00221378 = 0;
    *arg0 = 0;
}
