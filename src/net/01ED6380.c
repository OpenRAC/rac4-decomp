/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BC840;
extern s32 D_001BCA38;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01ED6380(s8 *obj, s32 arg1, s32 arg2)
{
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    if (obj == 0 || obj[0x15] == 0) {
        return -21;
    }
    obj[0x25] = 0;
    obj[0x14] = 0;
    D_001BCA38 = arg1;
    D_001BC840 = arg2;
    return func_01ED5DD0(1, 5, 0x26, (s32)obj) == 0 ? 0 : -5;
}
