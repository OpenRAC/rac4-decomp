#include "common.h"

extern void func_L01_00591C58(u8 *object, s8 type);

/* Calls func_L01_00591C58 with type 0 when the moby's state is 1, 4, 5 or 6. */
void func_L01_00512968(u8 *moby)
{
    u8 state = moby[0x20];
    if (state == 1 || state == 4 || state == 5 || state == 6)
        func_L01_00591C58(moby, 0);
}
