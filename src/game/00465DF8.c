/* cflags: */
/* C from the PAL source src/pal/game/00466640.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_0021DAE4;

// Clear the selected mode flags.
void func_00465DF8(s32 selector)
{
    switch (selector) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        D_0021DAE4 &= ~8;
        break;
    case 6:
        break;
    case 7:
        D_0021DAE4 &= ~0x200;
        break;
    case 0:
        D_0021DAE4 &= ~2;
        D_0021DAE4 &= ~4;
        D_0021DAE4 &= ~0x1000;
        D_0021DAE4 &= ~8;
        D_0021DAE4 &= ~0x10;
        break;
    }
}
