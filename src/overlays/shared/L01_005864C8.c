/* cflags: -O1 */
#include "common.h"

extern s32 D_0021DE10;
s32 D_0021EBD8 = 0;

/* Modes 1 and 0x15 allow only four states. Modes 0xF and 0x23 always reject. */
s32 func_L01_005864C8(void)
{
    s32 mode = D_0021DE10;
    s32 state;

    if (mode == 1 || mode == 0x15) {
        state = D_0021EBD8;
        if (state == 0xD || state == 0x11 || state == 0x15 || state == 0x1C)
            return 1;
        return 0;
    }
    if (mode == 0xF || mode == 0x23)
        return 0;
    return 1;
}
