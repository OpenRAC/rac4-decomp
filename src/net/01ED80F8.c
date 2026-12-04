/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BC938;
extern s32 D_001BCB30;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

typedef struct {
    u8 pad0[0x14];
    u8 f14;
    u8 pad15[7];
    u32 f1C;
} Type1;

s32 func_01ED80F8(Type1 *obj, s32 arg1, s32 arg2)
{
    u32 count;

    obj->f14 = 0;
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    count = obj->f1C;
    D_001BCB30 = arg1;
    D_001BC938 = arg2;
    if (count >= 100) {
        obj->f1C = 0;
    }
    return func_01ED5DD0(1, 0xF1, 0x24, (s32)obj) == 0 ? 0 : -5;
}
