/* cflags: -O2 -G8 -fno-strength-reduce */
/* PAL SCES_532.85. BYTES 46/96 (15 words). The first-slot clear moves after the search loop. Symbol bindings were checked in level 00 and vary across levels.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006ACF68 nonmatching/pal/shared/func_L00_006ACF68.c --diff
 */
#include "common.h"
extern s32 D_0021E734;
extern u32 D_002449C0[];

// Clears the first table slot that holds the supplied value.
void func_L00_006ACF68(s32 value)
{
    s32 index;
    s32 key = value;

    if (D_0021E734 != 1) return;

    index = 0;
    if (D_002449C0[0] != (u32)value) {
        do {
            index++;
            if (index >= 256) return;
            value = D_002449C0[index];
            if (value == key) {
                D_002449C0[index] = 0;
                return;
            }
        } while (1);
    } else {
        D_002449C0[0] = 0;
    }
}
