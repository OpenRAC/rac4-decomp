/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Not matching yet. BYTES 26/120 (10 words differ).
 * Differing instruction offsets include 0x2C, 0x30, 0x34, 0x38 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004F38A0 nonmatching/pal/l05_dark_cathedral/func_L05_004F38A0.c --diff
 */
#include "common.h"

extern s32 D_L05_00222678;
extern u8 D_L05_003A72F0[];
extern u8 D_L05_00223C28[];

void *func_L05_004F38A0(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = 28;
        return D_L05_003A72F0;
    case 13:
        *size = 4;
        return &D_L05_00222678;
    case 15:
        *size = 16;
        return D_L05_00223C28;
    default:
        return NULL;
    }
}
