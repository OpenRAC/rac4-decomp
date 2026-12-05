/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 2/108 (2 words differ).
 * A different temporary carries the upper address of the object pointer table at +0x24 and +0x28.
 * Same result in all 14 PAL placements; 70 address pairs resolve with their per-level PAL addresses.
 * Reproduce with
 * python3 tools/check_func.py --version pal func_L00_00673D78 nonmatching/pal/shared/func_L00_00673D78.c --diff
 */
#include "common.h"

extern u8 D_L00_00222FA8[];
extern s32 D_L00_00222FB8;
extern s32 D_L00_00222FBC;
extern u8 *D_L00_0032C400[];

void func_L00_00673D78(void)
{
    u8 *indices;
    s32 i;
    s32 count = D_L00_00222FB8;
    D_L00_00222FBC = 1;

    indices = D_L00_00222FA8;
    i = 0;
    if (count > 0) {
        do {
            u8 *object = D_L00_0032C400[*indices];
            *(u16 *)(object + 0x3C) |= 1;
            indices++;
            i++;
        } while (i < D_L00_00222FB8);
    }
}
