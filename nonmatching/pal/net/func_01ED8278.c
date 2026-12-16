/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 14/184 (6 words differ).
 * First differing words at +0x44, +0x4C, +0x64, +0x6C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01ED8278__pal nonmatching/pal/net/func_01ED8278.c --diff
 */
#include "common.h"

extern s32 D_00169D50;
extern s32 D_00169D54;
extern struct { s16 value; } D_00169D58;
extern s32 D_001BC9C8;
extern s32 D_001BCBC0;
extern s32 D_001BD310[];
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01ED8278__pal(u8 *obj, s32 arg1, s32 arg2)
{
    s32 v28;
    s32 v2C;

    obj[0x14] = 0;
    if (D_00169D50 != 1) {
        return -15;
    }
    if (D_00169D54 == 0) {
        return -16;
    }
    D_00169D58.value = 0;
    D_001BCBC0 = arg1;
    v2C = *(s32 *)(obj + 0x2C);
    v28 = *(s32 *)(obj + 0x28);
    D_001BD310[4] = v2C;
    D_001BD310[5] = v28;
    D_001BC9C8 = arg2;
    D_001BD310[0] = *(s32 *)(obj + 0x18);
    D_001BD310[1] = *(s32 *)(obj + 0x1C);
    D_001BD310[2] = *(s32 *)(obj + 0x20);
    D_001BD310[3] = *(s32 *)(obj + 0x24);
    return func_01ED5DD0(4, 0x12, 0x30, (s32)obj) == 0 ? 0 : -5;
}
