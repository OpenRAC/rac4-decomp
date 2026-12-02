/* Not matching yet. BYTES 10/108 (6 words differ).
 * Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00673D78 nonmatching/pal/shared/func_L00_00673D78.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x3C];
    u16 flags;
} FlaggedObject;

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
