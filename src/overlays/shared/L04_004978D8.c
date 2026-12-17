/* cflags: @ee29 -O2 -G8 */
#include "common.h"
extern s32 D_00221B00;
extern u8 D_003A4830[];
void *func_L04_004978D8(s32 arg0, s32 arg1, u32 *arg2) {
    switch (arg1) {
    case 0:
        *arg2 = 8;
        return &D_00221B00;
    case 6:
        *arg2 = 0xD0;
        return D_003A4830;
    default:
        return 0;
    }
}
