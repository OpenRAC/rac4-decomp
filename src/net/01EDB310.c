/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BCBDC;
extern s32 D_001BC9E4;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01EDB310(u8 *obj, s32 arg1, s32 arg2)
{
    obj[0xAC] = 0;
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    D_001BCBDC = arg1;
    D_001BC9E4 = arg2;
    return func_01ED5DD0(1, 0xB2, 0xB0, (s32)obj) == 0 ? 0 : -5;
}
