/* PAL SCES_532.85 near miss. BYTES 7/92 (4 words differ).
 * First differing words at +0x30, +0x44, +0x48, +0x4C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_004CB780 nonmatching/pal/game/func_004CB780.c --diff
 */
#include "common.h"

extern u8 D_0021EE98;
extern s32 D_0021EE54;
extern s32 D_0021EE58;

extern s32 func_004A3018(void);

s32 func_004CB780(void) {
    s64 var_v1;

    if (D_0021EE98 != 0) {
        return func_004A3018() == 1;
    }
    var_v1 = 0;
    if (D_0021EE54 == 0) {
        var_v1 = D_0021EE58 == 1;
    }
    return var_v1;
}
