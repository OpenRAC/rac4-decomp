/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A880 (NTSC-U func_0013A880, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 scf_is_t10k(void);
extern void func_00126C50(u32 *);
extern u8 D_0016FC1C[];
/* Returns the console's language setting. */
s32 scf_get_language(void) {
    u32 config[4];
    s32 language;
    func_00126C50(config);
    if (scf_is_t10k() != 0) {
        language = D_0016FC1C[0];
    } else {
        func_00126C50(config);
        if (((config[0] >> 13) & 7) == 0) {
            language = (config[0] >> 4) & 1;
        } else {
            language = (config[0] >> 16) & 0x1F;
        }
    }
    return language;
}
