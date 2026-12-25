/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern u8 D_003A0B98[];

/* For selector 16, stores 28 in `size` and returns the table at D_003A0B98; otherwise returns 0. */
void *func_L01_003CB138(s32 arg0, s32 selector, u32 *size)
{
    if (selector != 16)
        return 0;
    *size = 28;
    return D_003A0B98;
}
