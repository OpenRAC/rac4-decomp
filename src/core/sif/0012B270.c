/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123368 (NTSC-U func_00123368, commit 403f30a9) */
#include "common.h"

extern u8 D_001A9268[];
extern u8 D_00164684[];
extern s32 D_00164738[];
extern s32 func_0011A2DC();
/* Returns non-zero when the version string reported by the IOP file module matches neither of
   the two accepted versions. */
s32 func_0012B270(void) {
    u8 *expected_version = D_00164684;
    u8 *iop_version = D_001A9268;
    s32 mismatch = 0;
    if (func_0011A2DC(iop_version, expected_version, 4) != 0) {
        if (func_0011A2DC(iop_version, D_00164738[0], 4) != 0) {
            mismatch = func_0011A2DC(expected_version, D_00164738[0], 4) != 0;
        }
    }
    return mismatch;
}
