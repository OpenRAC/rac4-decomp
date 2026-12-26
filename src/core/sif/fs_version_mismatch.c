/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123368 (NTSC-U func_00123368, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 fs_iop_version[];
extern u8 sif_expected_iop_version[];
extern s32 D_00164738[];
extern s32 libc_memcmp();
/* Returns non-zero when the version string reported by the IOP file module matches neither of
   the two accepted versions. */
s32 fs_version_mismatch(void) {
    u8 *expected_version = sif_expected_iop_version;
    u8 *iop_version = fs_iop_version;
    s32 mismatch = 0;
    if (libc_memcmp(iop_version, expected_version, 4) != 0) {
        if (libc_memcmp(iop_version, D_00164738[0], 4) != 0) {
            mismatch = libc_memcmp(expected_version, D_00164738[0], 4) != 0;
        }
    }
    return mismatch;
}
