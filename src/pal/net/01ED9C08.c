/* cflags: @ee296 -O2 -G0 */
#include "common.h"
s32 func_01ED9C08__pal(u32 a, u32 b)
{
    switch (a) {
    case 4:
    case 5:
        if (b <= 1) goto failed;
    case 3:
    case 6:
        return 1;
    default:
failed:
        return 0;
    }
}
