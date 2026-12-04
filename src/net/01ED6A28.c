/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_00169D50;
extern s32 D_001BCA5C;
extern s32 D_001BC864;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01ED6A28(u8 *obj, s32 arg1, s32 arg2)
{
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    if (D_00169D50 == 1) {
        return -20;
    }
    D_001BCA5C = arg1;
    D_001BC864 = arg2;
    return func_01ED5DD0(1, 0x13, 0x46, (s32)obj) == 0 ? 0 : -5;
}
