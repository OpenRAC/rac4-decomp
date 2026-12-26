/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123368 (NTSC-U func_00123368, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 lf_server_version[];
extern u8 sif_expected_iop_version[];
extern s32 D_00164744[];
extern s32 libc_memcmp();
/* Returns 1 when the module loader's 4-byte version and the built-in one differ from each other
   and both differ from the alternative version, else 0. */
s32 lf_version_mismatch(void) {
    u8 *expected_version = sif_expected_iop_version;
    u8 *server_version = lf_server_version;
    s32 mismatch = 0;
    if (libc_memcmp(server_version, expected_version, 4) != 0) {
        if (libc_memcmp(server_version, D_00164744[0], 4) != 0) {
            mismatch = libc_memcmp(expected_version, D_00164744[0], 4) != 0;
        }
    }
    return mismatch;
}
