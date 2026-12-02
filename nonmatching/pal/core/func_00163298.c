/* cflags: -G16 */
/* Not matching yet. BYTES 80/112 (26 words differ).
 * Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00163298 nonmatching/pal/core/func_00163298.c --diff
 */
#include "common.h"

extern s32 D_0021E160[3];
extern u8 D_0021DC98[];
extern u8 D_0021DCA0[];

s32 func_00163298(s32 slot) {
    if (D_0021E160[slot] == 1) {
        if (D_0021DC98[slot] != 0) {
            return 0;
        }
        if (D_0021DCA0[slot] != 0) {
            return 0;
        }
        return 1;
    } else {
        if (D_0021DC98[slot] != 0) {
            return 0;
        }
        return 1;
    }
}
