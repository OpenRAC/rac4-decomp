/* cflags: -G16 -mno-split-addresses */
/* Not matching yet. BYTES 7/108 (3 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8.
 * Reproduce with
 * python tools/check_func.py --version pal func_00163308 nonmatching/pal/core/func_00163308.c --diff
 */
#include "common.h"

s32 D_0021E160[3] = {0};
extern u8 D_0021DC98[];
extern u8 D_0021DCA0[];

void func_00163308(void) {
    u8 *blocked = D_0021DC98;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (D_0021E160[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (D_0021DCA0[slot] == 0) {
                D_0021E160[slot] = 0;
            } else {
                D_0021DCA0[slot]--;
            }
        }
    }
}
