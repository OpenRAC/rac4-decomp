/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* PAL SCES_532.85 near miss. BYTES 20/120 (9 words differ).
 * The cases return in a different order, and the kind-13 address uses paired loads instead of the retail GP form.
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
    case 15:
        *size = 16;
        return D_L05_00223C28;
    case 13:
        *size = 4;
        return &D_L05_00222678;
    default:
        return NULL;
    }
}
