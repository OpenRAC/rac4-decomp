/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123368 (NTSC-U func_00123368, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern u8 D_001A9728[];
extern u8 D_00164684[];
extern s32 D_00164744[];
extern s32 func_0011A2DC();
/* Returns 1 when the module loader's 4-byte version and the built-in one differ from each other
   and both differ from the alternative version, else 0. */
s32 lf_version_mismatch(void) {
    u8 *expected_version = D_00164684;
    u8 *server_version = D_001A9728;
    s32 mismatch = 0;
    if (func_0011A2DC(server_version, expected_version, 4) != 0) {
        if (func_0011A2DC(server_version, D_00164744[0], 4) != 0) {
            mismatch = func_0011A2DC(expected_version, D_00164744[0], 4) != 0;
        }
    }
    return mismatch;
}
