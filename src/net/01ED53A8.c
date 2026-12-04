/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_001BC9C0;
extern s32 D_001BCBB8;
extern s32 func_01ED5DD0(s32, s32, s32, s32);

typedef struct {
    u8 pad0[0x14];
    u8 f14;
    u8 pad15[3];
    u32 f18;
} Type1;

s32 func_01ED53A8(Type1 *obj, s32 arg1, s32 arg2)
{
    u32 count;

    obj->f14 = 0;
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    count = obj->f18;
    D_001BCBB8 = arg1;
    D_001BC9C0 = arg2;
    if (count >= 100) {
        obj->f18 = 0;
    }
    return func_01ED5DD0(1, 0xD2, 0x28, (s32)obj) == 0 ? 0 : -5;
}
