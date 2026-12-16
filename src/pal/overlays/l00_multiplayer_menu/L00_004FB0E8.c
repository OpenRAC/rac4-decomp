/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 D_L00_00498E98;

s32 func_L00_004FB0E8(s32 mode)
{
    s32 previous = D_L00_00498E98;

    switch (mode) {
    case 1:
        D_L00_00498E98 |= 1;
        break;
    case 0:
        D_L00_00498E98 &= ~1;
        break;
    case 3:
        D_L00_00498E98 &= ~2;
        break;
    case 2:
        if (D_L00_00498E98 & 1)
            D_L00_00498E98 |= 2;
        break;
    case 8:
        previous = D_L00_00498E98;
        break;
    }
    return previous;
}
