/* Not matching yet. BYTES 22/76 (12 words differ).
 * Differing instruction offsets include 0xC, 0x10, 0x14, 0x18 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0059B9C8 nonmatching/pal/shared/func_L00_0059B9C8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x1D];
    u8 f1D;
    u8 pad1E[0x22];
} Entry;

typedef struct {
    Entry entries[32];
} Block;

extern Block D_002367D0[];
extern s32 D_00222248[];

void func_L00_0059B9C8(s32 index)
{
    s32 i;
    Block *block = &D_002367D0[index];

    for (i = 31; i >= 0; i--)
        block->entries[i].f1D = 0;
    D_00222248[index] = -1;
}
