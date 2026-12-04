/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BCC18;
extern s32 D_001BCA20;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01ED5CB8(u8 *obj, s32 arg1, s32 arg2)
{
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    D_001BCC18 = arg1;
    D_001BCA20 = arg2;
    return func_01ED5DD0(4, 0x2A, 0x15, (s32)obj) == 0 ? 0 : -5;
}
